//
// Created by flode on 04/03/2023.
//

#include "camera_3d.h"

camera_3d::camera_3d(object_3d* parent, camera* camera) : object_3d(parent)
{
	this->camera_ = camera;
	forward_vector_local_ = glm::vec3(0, 0, -1);
}

camera* camera_3d::get_camera() const
{
	return this->camera_;
}

void camera_3d::calculateView()
{
	this->camera_->calculateView(this->transform_global_, this->get_world_position(),
	                                            this->get_forward_vector());
}

int camera_3d::draw_self()
{
	return 0;
}
