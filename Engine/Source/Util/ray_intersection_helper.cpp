#include "ray_intersection_helper.h"

#define in_bounding_box(a, min,max) ((a)<(max)&&(a)>(min))

struct_intersection* ray_intersection_helper::ray_plane_intersection(glm::vec3 ray_origin,
                                                                   glm::vec3 ray_direction_normalized,
                                                                   glm::vec3 point_on_plane, glm::vec3 plane_normal)
{
	const auto intersection = new struct_intersection;
	ray_plane_intersection(intersection, ray_origin, ray_direction_normalized, point_on_plane, plane_normal);
	return intersection;
}

void ray_intersection_helper::ray_plane_intersection(struct_intersection* intersection, glm::vec3 ray_origin,
                                                   glm::vec3 ray_direction_normalized, glm::vec3 point_on_plane,
                                                   glm::vec3 plane_normal)
{
	if (dot(plane_normal, ray_direction_normalized) == 0.0)
	{
		intersection->intersected = false;
		return;
	}
	float d = -dot(plane_normal, point_on_plane);
	float t =
		-((dot(plane_normal, ray_origin) + d) /
			dot(plane_normal, ray_direction_normalized));

	intersection->collision_point = ray_origin + t * ray_direction_normalized;
	intersection->intersected = true;
}


//Ray and bounding box have to be in the same coordainte system
bool ray_intersection_helper::ray_bounding_box_intersection(glm::vec3 ray_origin,
                                                          glm::vec3 ray_direction, struct_bounding_box* bounding_box)
{
	bool first_intersection = false;
	const auto intersection = new struct_intersection;

	//max
	intersection->intersected = false;
	ray_plane_intersection(intersection, ray_origin, ray_direction,
	                       bounding_box->max, {1, 0, 0});
	if (intersection->intersected &&
		in_bounding_box(intersection->collision_point.y, bounding_box->min.y, bounding_box->max.y) &&
		in_bounding_box(intersection->collision_point.z, bounding_box->min.z, bounding_box->max.z)
	)
		return true;

	intersection->intersected = false;
	ray_plane_intersection(intersection, ray_origin, ray_direction,
	                       bounding_box->max, {0, 1, 0});
	if (intersection->intersected &&
		in_bounding_box(intersection->collision_point.x, bounding_box->min.x, bounding_box->max.x) &&
		in_bounding_box(intersection->collision_point.z, bounding_box->min.z, bounding_box->max.z)
	)
		return true;

	intersection->intersected = false;
	ray_plane_intersection(intersection, ray_origin, ray_direction,
	                       bounding_box->max, {0, 0, 1});
	if (intersection->intersected &&
		in_bounding_box(intersection->collision_point.x, bounding_box->min.x, bounding_box->max.x) &&
		in_bounding_box(intersection->collision_point.y, bounding_box->min.y, bounding_box->max.y)
	)
		return true;

	//min
	intersection->intersected = false;
	ray_plane_intersection(intersection, ray_origin, ray_direction,
	                       bounding_box->min, {1, 0, 0});
	if (intersection->intersected &&
		in_bounding_box(intersection->collision_point.y, bounding_box->min.y, bounding_box->max.y) &&
		in_bounding_box(intersection->collision_point.z, bounding_box->min.z, bounding_box->max.z)
	)
		return true;

	intersection->intersected = false;
	ray_plane_intersection(intersection, ray_origin, ray_direction,
	                       bounding_box->min, {0, 1, 0});
	if (intersection->intersected &&
		in_bounding_box(intersection->collision_point.x, bounding_box->min.x, bounding_box->max.x) &&
		in_bounding_box(intersection->collision_point.z, bounding_box->min.z, bounding_box->max.z)
	)
		return true;

	intersection->intersected = false;
	ray_plane_intersection(intersection, ray_origin, ray_direction,
	                       bounding_box->min, {0, 0, 1});
	if (intersection->intersected &&
		in_bounding_box(intersection->collision_point.x, bounding_box->min.x, bounding_box->max.x) &&
		in_bounding_box(intersection->collision_point.y, bounding_box->min.y, bounding_box->max.y)
	)
		return true;

	return false;
}

//return vector.w is 1 if the result is clamped to the points and 0 if its in between a and b
glm::vec4 ray_intersection_helper::proyect_point_on_line(glm::vec3 a, glm::vec3 b, glm::vec3 p)
{
	float distance_ab = distance(a, b);
	glm::vec3 a_b_n = normalize(b - a);
	glm::vec3 a_p = p - a;
	float d = dot(a_p, a_b_n);
	if (d < 0)
	{
		return {a, 1};
	}
	if (d > distance_ab)
	{
		return {b, 1};
	}

	return {a + a_b_n * d, 0};
}

bool ray_intersection_helper::sphere_triangle_intersection(glm::vec3 a, glm::vec3 b, glm::vec3 c,
                                                         glm::vec3 circle_pos, float circle_radius)
{
	auto a_b_ = proyect_point_on_line(a, b, circle_pos);
	auto b_c_ = proyect_point_on_line(b, c, circle_pos);
	auto c_a_ = proyect_point_on_line(c, a, circle_pos);


	return (
		distance(glm::vec3(a_b_), circle_pos) < circle_radius ||
		distance(glm::vec3(b_c_), circle_pos) < circle_radius ||
		distance(glm::vec3(c_a_), circle_pos) < circle_radius);
}

void ray_intersection_helper::get_closest_point_on_triangle(glm::vec3 v_0, glm::vec3 v_1, glm::vec3 v_2,
                                                          glm::vec3 circle_pos, struct_ray_cast_result* result)
{
	result->hit = false;
	glm::vec3 face_normal = cross(normalize(v_0 - v_1), normalize(v_0 - v_2));

	float d = -dot(face_normal, v_0);
	float t =
		-(dot(face_normal, circle_pos) + d);

	glm::vec3 hit_point = circle_pos + t * face_normal;


	auto c = glm::vec3();

	// Edge 0
	glm::vec3 edge0 = v_1 - v_0;
	glm::vec3 vp0 = hit_point - v_0;
	c = cross(edge0, vp0);
	if (dot(face_normal, c) < 0) return; // P is on the right side

	// Edge 1
	glm::vec3 edge1 = v_2 - v_1;
	glm::vec3 vp1 = hit_point - v_1;
	c = cross(edge1, vp1);
	if (dot(face_normal, c) < 0) return; // P is on the right side

	// Edge 2
	glm::vec3 edge2 = v_0 - v_2;
	glm::vec3 vp2 = hit_point - v_2;
	c = cross(edge2, vp2);
	if (dot(face_normal, c) < 0) return; // P is on the right side

	result->hit = true;
	result->hit_local = hit_point;
	result->hit_normal_local = face_normal;
}
