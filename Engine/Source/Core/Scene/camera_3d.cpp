//
// Created by flode on 04/03/2023.
//

#include "camera_3d.h"

camera_3d::camera_3d(object_3d* parent, render_context* renderContext) : object_3d(parent)
{
	this->renderContext_ = renderContext;
	forward_vector_local_ = glm::vec3(0, 0, -1);
}

void camera_3d::setRenderContext(render_context* renderContext)
{
	this->renderContext_ = renderContext;
}

render_context* camera_3d::getRenderContext()
{
	return this->renderContext_;
}

void camera_3d::calculateView()
{
	this->draw_self();
	this->renderContext_->camera->calculateView(this->transform_global_, this->get_world_position(),
	                                            this->get_forward_vector());
}

camera* camera_3d::get_camera() const
{
	return this->renderContext_->camera;
}

int camera_3d::draw_self()
{
	return 0;
}
