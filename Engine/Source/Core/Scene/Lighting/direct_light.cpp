#include "direct_light.h"

#define GLM_ENABLE_EXPERIMENTAL
#include <gtx/string_cast.hpp>

#include "../scene.h"
#include "../DebugPrimitives/line_3d.h"

direct_light::direct_light(object_3d* parent, unsigned int light_map_width, unsigned int light_map_height): light(parent)
{
	scene_->register_global_light(this);
	set_light_settings(10, 0.1, 100, 10);
	light_map_ = new texture_2d();
	light_map_->initialize_as_depth_map_render_target(light_map_width, light_map_height);
	light_map_fbo_ = new framebuffer_object();
	light_map_fbo_->attach_texture_as_depth_buffer(light_map_);
	debug_line_ = new line_3d(this, glm::vec3(0.0), -vec_z * 20.0f);
	debug_line_->color = glm::vec3(1, 224. / 255., 102. / 255.);
	this->name = "direct_light";

	direct_light_ubo_.allocate_ubo(GL_DYNAMIC_DRAW,1);
}

void direct_light::set_light_settings(float size, float near_plane, float far_plane, float light_camera_distance)
{
	size_ = size;
	near_plane_ = near_plane;
	far_plane_ = far_plane;
	light_height_ = light_camera_distance;
	on_light_changed();
}

void direct_light::render_to_light_map()
{
	light_map_fbo_->render_to_framebuffer();
}

void direct_light::draw_object_specific_ui()
{
	light::draw_object_specific_ui();
	bool c = false;
	c|= ImGui::DragFloat("Area covered by lightmapping", &size_);
	c|= ImGui::DragFloat("Light to camera distance", &light_height_);
	c|= ImGui::DragFloat("near plane", &near_plane_);
	c|= ImGui::DragFloat("far plane", &far_plane_);
	c|= ImGui::DragFloat("sun diameter expressed in degrees", &sun_diameter_);

	if (c)
	{
		on_light_changed();
	}
}

glm::vec3 direct_light::get_light_direction()
{
	return get_forward_vector();
}


void direct_light::set_light_center_position(glm::vec3 position)
{
	if (distance(position, light_center_position_) > light_pos_update_interval)
	{
		light_center_position_ = position;
		on_light_changed();
	}
}

void direct_light::on_light_changed()
{
	glm::mat4 light_projection = glm::ortho(-size_, size_, -size_, size_, near_plane_, far_plane_);
	auto light_pos = glm::mat4(1.0f);
	light_pos = translate(light_pos, light_center_position_ + get_forward_vector() * light_height_);
	light_pos = light_pos * toMat4(this->get_quaternion_rotation());

	light_matrix_ = light_projection * inverse(light_pos);

	auto l = ubo_direct_light_data {
		.light_direction = get_forward_vector(),
		.light_intensity = intensity,
		.light_color = color,
		.light_angle = glm::radians(sun_diameter_),
		.direct_light_light_space_matrix = light_matrix_,
	};
	direct_light_ubo_.update_uniform_buffer(&l);
}


