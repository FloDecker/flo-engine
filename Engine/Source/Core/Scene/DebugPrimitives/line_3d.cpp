#include "line_3d.h"

#include <gtc/type_ptr.hpp>
#include <gtx/dual_quaternion.hpp>

line_3d::line_3d(object_3d* parent, glm::vec3 pos_0, glm::vec3 pos_1): object_3d(
	parent)
{
	this->pos_0 = pos_0;
	this->pos_1 = pos_1;
	//TODO add directly to root
	//scene_root->addChild(this);
	set_positions(pos_0, pos_1);
}

int line_3d::draw_self()
{
	global_context_->default_color_debug_shader->use();
	global_context_->default_color_debug_shader->setUniformMatrix4("mMatrix", value_ptr(this->transform_global_));
	global_context_->default_color_debug_shader->setUniformMatrix4(
		"vMatrix", value_ptr(*this->render_context_->camera->getView()));
	global_context_->default_color_debug_shader->setUniformMatrix4(
		"pMatrix", value_ptr(*this->render_context_->camera->getProjection()));
	global_context_->default_color_debug_shader->set_uniform_vec3_f("cameraPosWS",
	                                                                value_ptr(
		                                                                *this->render_context_->camera->
		                                                                       getWorldPosition()));
	global_context_->default_color_debug_shader->set_uniform_vec3_f("color", value_ptr(color));
	global_context_->global_primitives.line->draw();
	return 1;
}

void line_3d::set_positions(glm::vec3 pos_0, glm::vec3 pos_1)
{
	this->pos_0 = pos_0;
	this->pos_1 = pos_1;
	float distance = glm::distance(pos_0, pos_1);
	this->set_scale(distance, distance, distance);
	this->set_position_global(pos_0);
	auto direction_normalized = normalize(pos_0 - pos_1);

	set_rotation_local(quatLookAt(direction_normalized, vec_y));
}
