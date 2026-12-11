#define GLM_ENABLE_EXPERIMENTAL

#include <iostream>
#include "GL/glew.h"
#include "GLFW/glfw3.h"
#include "Source/Core/Renderer/Shader/shader_program.h"
#include "Source/Core/Renderer/Primitives/vertex_array.h"
#include "Source/Core/Scene/object_3d.h"
#include "Source/Core/Scene/Primitive3D/mesh_3d.h"
#include "Source/Core/Renderer/render_context.h"
#include "gtx/string_cast.hpp"
#include "Source/Core/Editor/global_context.h"
#include "Source/Core/Renderer/Texture/texture_3d.h"
#include "Source/Core/Renderer/Texture/texture_2d.h"
#include "Source/Core/Scene/camera_3d.h"
#include "Source/Core/Scene/handle.h"
#include "Source/Core/Scene/ray_cast.h"
#include "Source/Core/Scene/scene.h"
#include "Source/Util/asset_loader.h"

#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"
#include "Source/Content/Materials/deferred_lit_material.h"
#include "Source/Core/GUI/gui_manager.h"
#include "Source/Core/GUI/performance_metrics_gui.h"
#include "Source/Core/GUI/scene_tools_gui.h"
#include "Source/Core/GUI/log_gui.h"
#include "Source/Core/GUI/object_info_gui.h"
#include "Source/Core/GUI/scene_tree_gui.h"
#include "Source/Core/PhysicsEngine/physics_engine.h"
#include "Source/Core/Renderer/ssbo.h"
#include "Source/Core/Renderer/Primitives/quad_fill_screen.h"
#include "Source/Core/Renderer/RenderPipeline/default_deferred_render_pipeline.h"
#include "Source/Core/Renderer/Shader/compute_shader.h"
#include "Source/Core/Renderer/Texture/texture_buffer_object.h"
#include "Source/Core/Scene/DebugPrimitives/line_3d.h"
#include "Source/External/eventpp/include/eventpp/callbacklist.h"
#include "Source/Core/Scene/Lighting/SkyBox/sky_box_atmospheric_scattering.h"
#include "Source/Core/Scene/Lighting/SkyBox/sky_box_hdr.h"
#include "Source/Core/Scene/Lighting/SkyBox/sky_box_simple_sky_sphere.h"
#include "Source/Core/Scene/Modifiers/Implementations/Colliders/box_collider.h"
#include "Source/Core/Scene/Primitive3D/plane_3d.h"
#include "Source/Core/Scene/SceneTools/ShGi.h"
#define WINDOW_HEIGHT (1080/2)
#define WINDOW_WIDTH (1920/2)

#define KEY_AMOUNT 350
#define MOUSE_BUTTON_AMOUNT 8


//low level input callbacks
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
void cursor_position_callback(GLFWwindow* window, double xpos, double ypos);
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
void window_changed_callback(GLFWwindow* window, int width, int height);

//input processing
void processInput(camera_3d* camera3D, scene* scene_context, GLFWwindow* window);


eventpp::CallbackList<void (glm::ivec2)> change_window_size_dispatcher;

bool keyPressed[KEY_AMOUNT];
bool keyClicked[KEY_AMOUNT];
bool keyReleased[KEY_AMOUNT];
bool mouseButtonsPressed[MOUSE_BUTTON_AMOUNT];
bool mouseButtonsClicked[MOUSE_BUTTON_AMOUNT];
bool mouseButtonsReleased[MOUSE_BUTTON_AMOUNT];

glm::vec2 mousePos;
glm::vec2 mouseNormalized;
auto windowSize = glm::ivec2(WINDOW_WIDTH,WINDOW_HEIGHT);
ImGuiIO* io = nullptr;

bool mouseCaptured;
glm::vec2 mouseLockPos; //to store the mouse position where the cursor is fixed

//TODO: this is temporary when there are multiple viewports this has to be managed dynamically 
::scene* current_scene = nullptr;
gui_manager* guiManager = nullptr;

//TEST: REMOVE ME
static rigid_body* rigid_body_mod;

bool show_engine_ui = true;

//fence to sync CPU and GPU after each tick cycle
GLsync main_thread_fence;

class Importer;

int main()
{
	printf("Start");
	if (!glfwInit())
	{
		std::cerr << "Couldn't init GLFW\n";
		return -1;
	}

	//// -- CREATE RENDER CONTEXT AND WINDOW -- ////
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
	GLFWwindow* window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Flo Engine", nullptr, nullptr);

	if (window == nullptr)
	{
		std::cerr << "Couldn't create window" << std::endl;
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(window);
	glewExperimental = GLFW_TRUE;
	glFrontFace(GL_CW);
	glEnable(GL_CULL_FACE);
	glCullFace(GL_FRONT);

	if (glewInit() != GLEW_OK)
	{
		std::cerr << "Window init failed\n";
		glfwDestroyWindow(window);
		glfwTerminate();
		return -1;
	}

	// --- IMGUI INIT -- //

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	io = &ImGui::GetIO();
	io->ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
	io->ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
	io->ConfigFlags |= ImGuiConfigFlags_DockingEnable;

	// Setup Platform/Renderer backends
	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init();


	// --- INITIALIZE ENGINE BACKEND FEATURES --- //

	//Init Global Context
	auto global_context = ::global_context();

	//compile default shader
	auto* default_shader = new shader_program();
	default_shader->loadFromFile("EngineContent/Shader/DefaultShader.glsl");
	default_shader->compile_shader();
	global_context.default_shader = default_shader;


	auto* default_color_shader = new shader_program();
	default_color_shader->loadFromFile("EngineContent/Shader/DebugColorChangable.glsl");
	default_color_shader->compile_shader();
	global_context.default_color_debug_shader = default_color_shader;

	auto light_pass_shader = new shader_program();
	light_pass_shader->set_shader_header_include(DEFAULT_HEADERS, false);
	light_pass_shader->render_method = NONE;
	light_pass_shader->loadFromFile("EngineContent/Shader/DepthOnlyLightpassShader.glsl");
	light_pass_shader->compile_shader();
	global_context.light_pass_depth_only_shader = light_pass_shader;

	global_context.global_primitives = {
		.cube = new cube,
		.line = new line,
		.plane = new primtitive_plane,
	};
	
	//Inti Scene Context
	//scene root
	//init scene context
	current_scene = new ::scene(&global_context, "Test Scene");
	auto scene_cam = new camera(WINDOW_WIDTH, WINDOW_HEIGHT, &change_window_size_dispatcher);
	//initialize render context


	glfwSwapInterval(0);//disable v sync

	//register interaction callbacks
	glfwSetKeyCallback(window, key_callback);
	glfwSetInputMode(window, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
	glfwSetCursorPosCallback(window, cursor_position_callback);
	glfwSetMouseButtonCallback(window, mouse_button_callback);
	glfwSetWindowSizeCallback(window, window_changed_callback);

	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LESS);
	
	auto editor3DCamera = new camera_3d(current_scene->get_root(), scene_cam);
	editor3DCamera->set_position_global(0,20,60);
	double renderFrameStart;


	/////// TEST STUF ///////


	//load textures 
	auto textureBase = new texture_2d;
	std::string pathTexture = "EngineContent/grass_base.png";
	textureBase->load_from_disk(pathTexture);

	auto textureNormal = new texture_2d;
	std::string pathTextureNormal = "EngineContent/grass_normal.png";
	textureNormal->load_from_disk(pathTextureNormal);
	
	//load HDR texture
	
	auto textureHDR = new texture_2d;
	std::string pathTextureHDR = "EngineContent/sundowner_overlook_4k.hdr";
	textureHDR->load_from_disk(pathTextureHDR);
	
	//load pbr brick texture
	
	auto brick_diffuse = texture_2d().load_from_disk("EngineContent/BrickTexture/brick_wall_006_diff_2k.png");
	auto brick_normal = texture_2d().load_from_disk("EngineContent/BrickTexture/brick_wall_006_nor_gl_2k.png");
	auto brick_rough = texture_2d().load_from_disk("EngineContent/BrickTexture/brick_wall_006_rough_2k.png");
	auto brick_ao = texture_2d().load_from_disk("EngineContent/BrickTexture/brick_wall_006_ao_2k.png");
	
	auto brick_material = deferred_lit_material();
	brick_material.set_color(brick_diffuse);
	brick_material.set_normal(brick_normal);
	brick_material.set_roughness(brick_rough);
	brick_material.set_ao(brick_ao);
	brick_material.set_uv_scale(40);
	brick_material.compile_shader();
	


	//load models 
	auto plane = load_model("EngineContent/Plane.fbx");
	plane->initializeVertexArrays();
	
	auto me_temple = load_model("EngineContent/temple.fbx");
	me_temple->initializeVertexArrays();

	auto sphere = load_model("EngineContent/Sphere.fbx");
	sphere->initializeVertexArrays();

	auto cube = load_model("EngineContent/Cube.fbx");
	cube->initializeVertexArrays();

	auto me_test_building = load_model("EngineContent/closedSpaceTest.fbx");
	me_test_building->initializeVertexArrays();
	
	auto me_test_landscape = load_model("EngineContent/Landscape.fbx");
	me_test_landscape->initializeVertexArrays();

	auto me_test_triangle = load_model("EngineContent/Triangle.fbx");
	me_test_triangle->initializeVertexArrays();

	auto me_inertia_test = load_model("EngineContent/inertiaTest_mass_center.fbx");
	me_inertia_test->initializeVertexArrays();

	auto me_simple_building = load_model("EngineContent/SimpleBuilding.fbx");
	me_simple_building->initializeVertexArrays();
	
	auto me_brutalist = load_model("EngineContent/brutalist.fbx");
	me_brutalist->initializeVertexArrays();

	auto me_city = load_model("EngineContent/city.fbx");
	me_city->initializeVertexArrays();

	//init shaders
	
	auto* worldPosMat = new shader_program();
	worldPosMat->loadFromFile("EngineContent/Shader/WorldPosition.glsl");
	worldPosMat->compile_shader();
	
	auto* grey_shader = new shader_program();
	grey_shader->loadFromFile("EngineContent/Shader/BasicGrey.glsl");
	grey_shader->compile_shader();

	auto* green_shader = new shader_program();
	green_shader->loadFromFile("EngineContent/Shader/BasicGreen.glsl");
	green_shader->compile_shader();

	auto* emissive_shader = new shader_program();
	emissive_shader->loadFromFile("EngineContent/Shader/BasicEmissive.glsl");
	emissive_shader->compile_shader();
	
	auto* sh_test = new shader_program();
	sh_test->loadFromFile("EngineContent/Shader/TestSphericalHarmonics.glsl");
	sh_test->compile_shader();
	

	/////ADD SCENE GEOMETRY:
	
	auto sky_sphere = new sky_box_hdr(current_scene->get_root(),textureHDR);
	//auto sky_sphere = new sky_box_simple_sky_sphere(current_scene->get_root());
	//auto sky_sphere = new sky_box_atmospheric_scattering(current_scene->get_root());
	
	//TODO: this call should be automatically called when changing the scene
	current_scene->recalculate_from_root();

	//ADD DIRECT LIGHT
	auto direct_scene_light = new direct_light(current_scene->get_root(), 2048, 2048);
	direct_scene_light->set_rotation_local_degrees(-44, -9, 0);
	direct_scene_light->intensity = 2.5;
	direct_scene_light->set_light_settings(150,0.01,100,60);


	
	auto emissive_cube = new mesh_3d(current_scene->get_root(), cube);
	emissive_cube->name = "emissive_cube";
	emissive_cube->set_material(emissive_shader);

	auto object_plane = new mesh_3d(current_scene->get_root(), plane);
	object_plane->name = "plane_light";
	object_plane->set_material(brick_material.shader());
	object_plane->set_position_global(0, 3, 0);
	object_plane->set_rotation_local_degrees(-90, 0, 0);
	object_plane->set_scale(255, 255, 1);

	auto object_house = new mesh_3d(current_scene->get_root(), me_test_building);
	object_house->name = "object_house";
	object_house->set_material(grey_shader);
	object_house->set_position_global(-40,-2,4);
	object_house->set_rotation_local_degrees(-90,0,0);

	auto object_landscape = new mesh_3d(current_scene->get_root(), me_test_landscape);
	object_landscape->name = "object_landscape";
	object_landscape->set_material(green_shader);
	object_landscape->set_position_global(0,0,0);
	object_landscape->set_rotation_local_degrees(-90,0,0);
	object_landscape->set_scale(2);

	auto object_brutalist = new mesh_3d(current_scene->get_root(), me_brutalist);
	object_brutalist->name = "object_brutalist";
	object_brutalist->set_material(grey_shader);
	object_brutalist->set_position_global(-12,-40,40);
	object_brutalist->set_rotation_local(0,0,0);

	auto object_city = new mesh_3d(current_scene->get_root(), me_city);
	object_city->name = "object_city";
	object_city->set_material(grey_shader);
	object_city->set_position_global(-12,-20,40);
	object_city->set_rotation_local(-90,0,0);

	
	auto object_simple_building = new mesh_3d(current_scene->get_root(), me_simple_building);
	object_simple_building->name = "object_simple_building";
	object_simple_building->set_material(grey_shader);
	object_simple_building->set_position_global(-90,2,0);
	object_simple_building->set_rotation_local_degrees(-90,-90,0);
	object_simple_building->set_scale(1.5f);
	
	auto object_temple = new mesh_3d(current_scene->get_root(), me_temple);
	object_temple->name = "me_temple";
	object_temple->set_material(grey_shader);
	object_temple->set_position_global(28,2,6);
	object_temple->set_rotation_local_degrees(-90,-90,0);
	object_temple->set_scale(2);

	
	auto object_sphere = new mesh_3d(current_scene->get_root(), sphere);
	object_sphere->name = "sphere";
	object_sphere->set_material(sh_test);
	object_sphere->set_position_global(0,0,0);
	object_sphere->set_rotation_local(0,0,0);
	
	//TEST:
	auto spherical_harmonics = new sh_gi(current_scene);
	spherical_harmonics->load_cube_map_into_buffer(textureHDR,0);
	

	//WIDNOWS
	//INTI GUI MANAGER
	guiManager = new gui_manager();
	guiManager->addGUI(new log_gui(&global_context));
	guiManager->addGUI(new performance_metrics_gui(global_context.performance_metrics));
	guiManager->addGUI(new scene_tree_gui(current_scene));
	guiManager->addGUI(new object_info_gui(current_scene));
	guiManager->addGUI(new scene_tools_gui(current_scene));
	
	
	//create render-pipeline
	auto render_pipeline = default_deferred_render_pipeline(current_scene);
	render_pipeline.add_size_change_listener(&change_window_size_dispatcher);
	
	//create framebuffer for camera
	auto camera_render_target_texture = texture_2d();
	camera_render_target_texture.initialize_as_frame_buffer(windowSize.x,windowSize.y,GL_RGB16F, GL_RGB, GL_FLOAT,GL_LINEAR);
	
	auto camera_render_target = framebuffer_object();
	camera_render_target.attach_texture_as_color_buffer(&camera_render_target_texture,0);
	
	scene_cam->set_render_target(&camera_render_target);
	
	
	auto draw_framebuffer = new shader_program();
	draw_framebuffer->loadFromFile("EngineContent/Shader/DrawFramebuffer.glsl");
	draw_framebuffer->set_shader_header_include(DEFAULT_HEADERS, false);
	draw_framebuffer->render_method = NONE;
	draw_framebuffer->compile_shader();
	draw_framebuffer->addTexture(&camera_render_target_texture,"framebuffer_texture");

	
	auto quad_screen = new quad_fill_screen();
	quad_screen->load();
	


	//// ------ RENDER LOOP ------ ////
	while (!glfwWindowShouldClose(window))
	{
		renderFrameStart = glfwGetTime();
		global_context.performance_metrics->start_measuring(tick_cycle_time);

		glfwPollEvents(); //input events
		processInput(editor3DCamera, current_scene, window); //low level input processing
		editor3DCamera->calculateView();
		
		//IMGUI
		if (show_engine_ui)
		{
			ImGui_ImplOpenGL3_NewFrame();
			ImGui_ImplGlfw_NewFrame();
			ImGui::NewFrame();

			//draw engine UI
			guiManager->tickGUI();
		}
		sh_test->recompile_if_changed();
		spherical_harmonics->update_shaders();
		//PHYSICS
		//if handler is attached to rigid body
		//-> calculate velocity from dragging the object
		//-> suspend physics calculation for this object

		global_context.performance_metrics->start_measuring(physics);
		if (current_scene->handle()->is_attached())
		{
			auto modifiers = current_scene->handle()->attached_object_3d()->get_modifiers_by_id(10);
			for (auto modifier : modifiers)
			{
				auto r = dynamic_cast<rigid_body*>(modifier);
				if (r != nullptr)
				{
					glm::vec3 handler_delta = (current_scene->handle()->get_world_position() - current_scene->handle()->last_pos_) *
						static_cast<float>(1.0f / global_context.last_frame_time);
					r->set_velocity(handler_delta);
					r->set_angular_momentum(glm::vec3());
					r->skip_next_step = true;
					current_scene->handle()->last_pos_ = current_scene->handle()->get_world_position();
					//printf("handler delta = %s\n",glm::to_string(handler_delta).c_str());
				}
			}
		}

		//run physics step
		current_scene->get_physics_engine()->evaluate_physics_step(global_context.last_frame_time);
		
		global_context.performance_metrics->stop_and_store_measuring(physics);
		
		// show render result
		render_pipeline.render(scene_cam);
		
		
		//draw results of camera to screen
		
		glBindFramebuffer(GL_FRAMEBUFFER, 0); 
		glViewport(0, 0, windowSize.x, windowSize.y);
		glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		glDisable(GL_DEPTH_TEST);
		
		draw_framebuffer->use();
		quad_screen->draw();
		
		
		if (show_engine_ui)
		{
			ImGui::Render();
			ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
		}

		//swap front and back buffer
		glfwSwapBuffers(window);

		//clear clicked / released arrays
		memset(keyClicked, 0, KEY_AMOUNT * sizeof(bool));
		memset(keyReleased, 0, KEY_AMOUNT * sizeof(bool));
		memset(mouseButtonsClicked, 0, MOUSE_BUTTON_AMOUNT * sizeof(bool));
		memset(mouseButtonsReleased, 0, MOUSE_BUTTON_AMOUNT * sizeof(bool));

		glFlush();
		main_thread_fence = glFenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);
		GLenum result = glClientWaitSync(main_thread_fence, GL_SYNC_FLUSH_COMMANDS_BIT, 1000000);
		if (result == GL_ALREADY_SIGNALED || result == GL_CONDITION_SATISFIED) {
			// Render thread has finished
		}
		glDeleteSync(main_thread_fence);
		global_context.last_frame_time = glfwGetTime() - renderFrameStart;
		global_context.performance_metrics->stop_and_store_measuring(tick_cycle_time);

	}

	if (show_engine_ui)
	{
		ImGui_ImplOpenGL3_Shutdown();
        	ImGui_ImplGlfw_Shutdown();
        	ImGui::DestroyContext();
	}
	

	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	switch (action)
	{
	case GLFW_RELEASE:
		keyPressed[key] = false;
		keyReleased[key] = true;
		break;
	case GLFW_PRESS:
		keyPressed[key] = true;
		keyClicked[key] = true;
		break;
	default:
		break;
	}
}

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
	switch (action)
	{
	case GLFW_RELEASE:
		mouseButtonsPressed[button] = false;
		mouseButtonsReleased[button] = true;
		break;
	case GLFW_PRESS:
		mouseButtonsPressed[button] = true;
		mouseButtonsClicked[button] = true;
		break;
	default:
		break;
	}

	io->AddMouseButtonEvent(button, action);
}

void cursor_position_callback(GLFWwindow* window, double xpos, double ypos)
{
	mousePos = {xpos, ypos};
	mouseNormalized = {xpos / windowSize.x, ypos / windowSize.y};
	//std::printf("mouse pos: %f , %f ", xpos, ypos);
	io->AddMousePosEvent(xpos, ypos);
}

void window_changed_callback(GLFWwindow* window, int width, int height)
{
	windowSize = {width, height};
	//std::printf("window changed %i, %i", width, height);
	change_window_size_dispatcher(glm::ivec2(width, height));
}

#define CAMERA_SPEED 40 //TODO: make runtime changeable
#define CAMERA_ROTATION_SPEED 0.05

//TODO: generalize this especially mouse capture
void processInput(camera_3d* camera3D, scene* scene_context, GLFWwindow* window)
{
	if (!io->WantCaptureMouse)
	{
		glm::vec2 cursorDelta;
		//capture mouse when right-clicking in window
		if (mouseButtonsClicked[GLFW_MOUSE_BUTTON_RIGHT])
		{
			mouseLockPos = mousePos;
			mouseCaptured = true;
		}

		if (mouseButtonsReleased[GLFW_MOUSE_BUTTON_RIGHT])
		{
			mouseLockPos = {0, 0};
			mouseCaptured = false;
		}

		if (mouseCaptured)
		{
			cursorDelta = mousePos - mouseLockPos;
			glfwSetCursorPos(window, mouseLockPos.x, mouseLockPos.y);
			camera3D->set_rotation_local(
				glm::vec3(glm::radians(cursorDelta.y * CAMERA_ROTATION_SPEED),
				          glm::radians(cursorDelta.x * CAMERA_ROTATION_SPEED), 0) + camera3D->get_local_rotation());
		}
		else
		{
			auto inverse_projection = inverse(*(camera3D->get_camera()->getProjection()));
			auto inverse_view = camera3D->get_global_transform();

			auto ray_target = inverse_projection * glm::vec4(mouseNormalized.x * 2 - 1, -mouseNormalized.y * 2 + 1, 1.0,
			                                                 1.0);
			ray_target.w = 0;

			auto ray_direction = inverse_view * normalize(ray_target);
			auto ray_origin = camera3D->get_world_position();


			if (mouseButtonsReleased[GLFW_MOUSE_BUTTON_LEFT])
			{
				if (current_scene->handle()->is_moving_coord())
				{
					current_scene->handle()->editor_release_handle();
				}
				else
				{
					//if handle is active check first intersection with handle
					struct_ray_cast_result a = current_scene->ray_cast_in_scene_unoptimized(
						ray_origin, ray_direction, 100000, VISIBILITY);
					if (a.hit)
					{
						current_scene->select_object(a.object_3d);
					}
					else
					{
						current_scene->deselect();
					}
				}
			}
			else if (mouseButtonsPressed[GLFW_MOUSE_BUTTON_LEFT])
			{
				if (current_scene->handle()->is_attached())
				{
					if (current_scene->handle()->is_moving_coord())
					{
						current_scene->handle()->editor_move_handle(ray_origin, ray_direction);
					}
					else
					{
						current_scene->handle()->editor_click_handle(ray_origin, ray_direction);
					}
				}
			}
			else if (mouseButtonsPressed[GLFW_MOUSE_BUTTON_MIDDLE])
			{
				rigid_body_mod->apply_force_ws(ray_direction, ray_origin, 100);
			}
		}
	}
	if (keyClicked[GLFW_KEY_F] && current_scene->has_selected_object())
	{
		auto pos = current_scene->get_selected_object()->get_world_position() - camera3D->get_forward_vector() * 10.0f;
		camera3D->set_position_global(pos);
	}

	if (keyClicked[GLFW_KEY_H]) show_engine_ui = !show_engine_ui;
	
	auto cameraInput = glm::vec2(0, 0);
	if (keyPressed[GLFW_KEY_W]) cameraInput += glm::vec2(1, 0);
	if (keyPressed[GLFW_KEY_S]) cameraInput += glm::vec2(-1, 0);
	if (keyPressed[GLFW_KEY_D]) cameraInput += glm::vec2(0, 1);
	if (keyPressed[GLFW_KEY_A]) cameraInput += glm::vec2(0, -1);

	if ((cameraInput.x > 0 || cameraInput.y > 0)) cameraInput = normalize(cameraInput);

	camera3D->set_position_local(

		camera3D->get_forward_vector() *
		static_cast<float>(cameraInput.x * scene_context->get_global_context()->last_frame_time *
			CAMERA_SPEED) +
		camera3D->get_right_vector() *
		static_cast<float>(cameraInput.y * scene_context->get_global_context()->last_frame_time *
			CAMERA_SPEED) +
		camera3D->get_world_position());
}
