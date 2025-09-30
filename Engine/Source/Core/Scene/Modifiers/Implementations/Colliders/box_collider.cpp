#include "box_collider.h"

#define GLM_ENABLE_EXPERIMENTAL
#include <gtx/string_cast.hpp>

#include "../../../object_3d.h"

void box_collider::ray_intersection_local_space(glm::vec3 ray_origin_ls, glm::vec3 ray_direction_ls, float ray_length,
                                                bool ignore_back_face, struct_ray_cast_result* ray_cast_result_out)
{
	bounding_box_helper::ray_axis_aligned_bb_intersection(&bounding_box, ray_origin_ls, ray_direction_ls,
	                                                    ray_cast_result_out);
}

void box_collider::set_box(glm::vec3 max, glm::vec3 min)
{
	bounding_box.max = max;
	bounding_box.min = min;
}


struct_intersection box_collider::check_intersection(collider_modifier* other)
{
	return other->check_intersection_with(this);
}


struct_intersection box_collider::check_intersection_with(box_collider* box)
{
	struct_intersection c = bounding_box_helper::are_intersecting(&this->bounding_box, &box->bounding_box,
	                                                            this->parent->get_global_transform(),
	                                                            box->parent->get_global_transform());
	if (c.intersected)
	{
		std::printf("Intersection local: %s \n", glm::to_string(c.collision_point).c_str());

		c.collision_normal = box->parent->transform_vector_to_world_space(c.collision_normal);
	}

	return c;
}

struct_intersection box_collider::check_intersection_with(mesh_collider* mesh)
{
	std::cerr << "function not implemented box_collider::check_intersection_with\n";
	return struct_intersection();
}

glm::vec3 box_collider::get_center_of_mass_local()
{
	return bounding_box_helper::get_center_of_bb(&bounding_box);
}

void box_collider::scatter_points_on_surface(std::vector<vertex>* points, float points_per_square_meter)
{
}


void box_collider::is_in_proximity(glm::vec3 center_ws, float radius, struct_ray_cast_result* result)
{
}


struct_bounding_box box_collider::calculate_world_space_bounding_box_internal_()
{
	struct_bounding_box result;
	bounding_box_helper::transform_local_bb_to_world_space_axis_aligned(&result, &bounding_box,
	                                                                  this->parent->get_global_transform());
	return result;
}
