#include "AbstractVoxelizer.h"

AbstractVoxelizer::AbstractVoxelizer(object_3d* parent): object_3d(parent)
{
}

struct_bounding_box* AbstractVoxelizer::get_as_bounding_box()
{
	auto transform_global = get_global_transform();
	glm::vec3 upper_right_corner = round(transform_global * glm::vec4(1, 1, 1, 1));
	glm::vec3 lower_left_corner = round(transform_global * glm::vec4(-1, -1, -1, 1));
	return new struct_bounding_box{lower_left_corner, upper_right_corner};
}
