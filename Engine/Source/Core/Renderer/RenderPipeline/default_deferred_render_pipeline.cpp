#include "default_deferred_render_pipeline.h"

#include "../Texture/texture_2d.h"
#include "../Shader/shader_program.h"
#include "../../Scene/scene.h"
#include "GL/glew.h"
#include "../render_context.h"

default_deferred_render_pipeline::default_deferred_render_pipeline(scene* scene) : abstract_render_pipeline(scene)
{
	
	//INIT G buffer 

	//albedo
    auto framebuffer_texture_albedo = new texture_2d();
    framebuffer_texture_albedo->initialize_as_frame_buffer(default_render_target_dimensions_.x, default_render_target_dimensions_.y, GL_RGBA16F, GL_RGBA, GL_FLOAT,GL_LINEAR);

	//roughness metallic ao
    auto framebuffer_texture_roughness_metallic_ao = new texture_2d();
    framebuffer_texture_roughness_metallic_ao->initialize_as_frame_buffer(default_render_target_dimensions_.x, default_render_target_dimensions_.y, GL_RGBA, GL_RGBA, GL_UNSIGNED_BYTE,GL_LINEAR);

	//normal
	auto framebuffer_texture_normal = new texture_2d();
	framebuffer_texture_normal->initialize_as_frame_buffer(default_render_target_dimensions_.x, default_render_target_dimensions_.y, GL_RGB16F, GL_RGB, GL_FLOAT,GL_LINEAR);

	//surface normal
	auto framebuffer_texture_surface_normal = new texture_2d();
	framebuffer_texture_surface_normal->initialize_as_frame_buffer(default_render_target_dimensions_.x, default_render_target_dimensions_.y, GL_RGB16F, GL_RGB, GL_FLOAT,GL_LINEAR);

	//pos
	auto framebuffer_texture_ws = new texture_2d();
	framebuffer_texture_ws->initialize_as_frame_buffer(default_render_target_dimensions_.x, default_render_target_dimensions_.y, GL_RGB32F, GL_RGB, GL_FLOAT,GL_LINEAR);

	//emissive
	auto framebuffer_texture_emissive = new texture_2d();
	framebuffer_texture_emissive->initialize_as_frame_buffer(default_render_target_dimensions_.x, default_render_target_dimensions_.y, GL_RGB16F, GL_RGB, GL_FLOAT,GL_LINEAR);

	//g-buffer-flags
	auto framebuffer_render_flags = new texture_2d();
	framebuffer_render_flags->initialize_as_frame_buffer(default_render_target_dimensions_.x, default_render_target_dimensions_.y, GL_R16UI, GL_RED_INTEGER, GL_UNSIGNED_SHORT,GL_NEAREST);

	//depth
	auto framebuffer_texture_depth = new texture_2d();
	framebuffer_texture_depth->initialize_as_depth_map_render_target(default_render_target_dimensions_.x, default_render_target_dimensions_.y);

	g_buffer_ = framebuffer_object();
	g_buffer_.attach_texture_as_color_buffer(framebuffer_texture_ws, 0); //THIS IS ALSO USED ELSEWHERE DON'T CHANGE ATTACHMENT IDS
	g_buffer_.attach_texture_as_color_buffer(framebuffer_texture_normal, 1);
	g_buffer_.attach_texture_as_color_buffer(framebuffer_texture_albedo, 2);
	g_buffer_.attach_texture_as_color_buffer(framebuffer_render_flags, 3);
	g_buffer_.attach_texture_as_color_buffer(framebuffer_texture_roughness_metallic_ao, 4);
	g_buffer_.attach_texture_as_color_buffer(framebuffer_texture_emissive, 5);
	g_buffer_.attach_texture_as_color_buffer(framebuffer_texture_surface_normal, 6);
	g_buffer_.attach_texture_as_depth_buffer(framebuffer_texture_depth);
	
	
	
	//final light pass buffer
	auto framebuffer_final_light_pass = new texture_2d();
	framebuffer_final_light_pass->initialize_as_frame_buffer(default_render_target_dimensions_.x, default_render_target_dimensions_.y, GL_RGB16F, GL_RGB, GL_FLOAT,GL_LINEAR);

	light_pass_buffer_ = framebuffer_object();
	light_pass_buffer_.attach_texture_as_color_buffer(framebuffer_final_light_pass,0);
	
	//TODO light_pass_buffer_.add_size_change_listener(&change_window_size_dispatcher);



	post_processing_pass_shader_ = new shader_program();
	post_processing_pass_shader_->loadFromFile("EngineContent/Shader/PostProcessing.glsl");
	post_processing_pass_shader_->set_shader_header_include(DEFAULT_HEADERS, false);
	post_processing_pass_shader_->render_method = NONE;
	post_processing_pass_shader_->compile_shader();
	post_processing_pass_shader_->addTexture(framebuffer_texture_ws, "gPos");
	post_processing_pass_shader_->addTexture(framebuffer_texture_normal, "gNormal");
	post_processing_pass_shader_->addTexture(framebuffer_texture_albedo, "gAlbedo");
	post_processing_pass_shader_->addTexture(framebuffer_texture_emissive, "gEmissive");
	post_processing_pass_shader_->addTexture(framebuffer_texture_depth, "dpeth_framebuffer");
	post_processing_pass_shader_->addTexture(framebuffer_texture_roughness_metallic_ao, "gRoughnessMetallicAo");
	post_processing_pass_shader_->addTexture(framebuffer_render_flags, "gRenderFlags");
	post_processing_pass_shader_->addTexture(scene_->get_scene_direct_light()->light_map(), "direct_light_map_texture");
	post_processing_pass_shader_->addTexture(framebuffer_final_light_pass, "light_pass_result");

	
	light_pass_shader_ = new shader_program();
	light_pass_shader_->loadFromFile("EngineContent/Shader/PBRLighting.glsl");
	light_pass_shader_->set_shader_header_include(DEFAULT_HEADERS, false);
	light_pass_shader_->render_method = NONE;
	light_pass_shader_->compile_shader();
	light_pass_shader_->addTexture(framebuffer_texture_ws, "gPos");
	light_pass_shader_->addTexture(framebuffer_texture_normal, "gNormal");
	light_pass_shader_->addTexture(framebuffer_texture_surface_normal, "gSurfaceNormal");
	light_pass_shader_->addTexture(framebuffer_texture_albedo, "gAlbedo");
	light_pass_shader_->addTexture(framebuffer_texture_emissive, "gEmissive");
	light_pass_shader_->addTexture(framebuffer_texture_depth, "dpeth_framebuffer");
	light_pass_shader_->addTexture(framebuffer_texture_roughness_metallic_ao, "gRoughnessMetallicAo");
	light_pass_shader_->addTexture(framebuffer_render_flags, "gRenderFlags");
	light_pass_shader_->addTexture(scene_->get_scene_direct_light()->light_map(), "direct_light_map_texture");
	
	
	quad_screen_ = new quad_fill_screen();
	quad_screen_->load();

}

void default_deferred_render_pipeline::render(camera* camera)
{
	
	//TODO: find a better way to update shaders -> testing only
	light_pass_shader_->recompile_if_changed();
	post_processing_pass_shader_->recompile_if_changed();
	
	auto render_context = render_context::render_context();
	render_context.camera = camera;
	render_context.light = scene_->get_scene_direct_light();
	render_context.default_shader = scene_->get_global_context()->default_shader;
	
	
	// DEPTH ONLY DIRECT LIGHT PASS :
	
	scene_->get_global_context()->performance_metrics->start_measuring(pass_direct_light);
	
	glEnable(GL_DEPTH_TEST);
	if (scene_->has_direct_light())
	{
		const auto direct_light = scene_->get_scene_direct_light();
		auto depth_only_render_context = render_context::render_context();
     	depth_only_render_context.light_pass_depth_only_shader = scene_->get_global_context()->light_pass_depth_only_shader;
     	depth_only_render_context.pass = render_pass_depth_only;
     	depth_only_render_context.light = direct_light;
     	depth_only_render_context.camera = camera;
     	
		direct_light->set_light_center_position(*camera->getWorldPosition());
		direct_light->render_to_light_map();

		scene_->draw_scene(&depth_only_render_context);
		direct_light->light_map()->generate_mip_map();
	}
	
	scene_->get_global_context()->performance_metrics->stop_and_store_measuring(pass_direct_light);

		
	// G-Buffers pass
	scene_->get_global_context()->performance_metrics->start_measuring(pass_g_buffer);
	

	g_buffer_.render_to_framebuffer();

	//draw debug elements
	scene_->draw_debug_tools();
		
	//draw scene elements
	scene_->draw_scene(&render_context);
	scene_->get_global_context()->performance_metrics->stop_and_store_measuring(pass_g_buffer);
	
	
	

	// Light pass
	
	scene_->get_global_context()->performance_metrics->start_measuring(pass_light_pass);
	
	glDisable(GL_DEPTH_TEST);

	light_pass_buffer_.render_to_framebuffer();
	light_pass_shader_->use();
	light_pass_shader_->set_uniform_vec3_f("cameraPosWs",glm::value_ptr(*camera->getWorldPosition()));
	quad_screen_->draw();
	
	scene_->get_global_context()->performance_metrics->stop_and_store_measuring(pass_light_pass);
	
	// Post-processing pass
	
	camera->use(); //render to the render target of the camera 
	
	post_processing_pass_shader_->use();
	post_processing_pass_shader_->set_uniform_vec3_f("cameraPosWs", glm::value_ptr(*camera->getWorldPosition()));
	post_processing_pass_shader_->setUniformMatrix4("projection_matrix", glm::value_ptr(*camera->getProjection()));
	post_processing_pass_shader_->setUniformMatrix4("view_matrix", glm::value_ptr(*camera->getView()));
	quad_screen_->draw();
	

}

default_deferred_render_pipeline::~default_deferred_render_pipeline()
{
	delete quad_screen_;
}

void default_deferred_render_pipeline::resize_attach_textures(unsigned x, unsigned y)
{
	light_pass_buffer_.resize_attach_textures(x,y);
	g_buffer_.resize_attach_textures(x,y);
}

