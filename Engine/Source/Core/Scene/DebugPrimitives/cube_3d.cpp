#include "cube_3d.h"

#include <gtc/type_ptr.hpp>

cube_3d::cube_3d(object_3d* parent) : object_3d(parent)
{
	cube_ = new cube();
	cube_->load();
}

int cube_3d::draw_self()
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
	cube_->draw();
	return 1;
}
