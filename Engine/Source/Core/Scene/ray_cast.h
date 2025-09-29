#pragma once
#include "scene.h"
#include "../CommonDataStructures/struct_ray_cast_result.h"
#include "../../Util/ray_intersection_helper.h"

class ray_cast
{
public:
	//ray cast in scene
	static struct_ray_cast_result scene_ray_cast(
		scene* scene_context,
		glm::vec3 ray_cast_origin,
		glm::vec3 ray_cast_direction,
		float length,
		bool ignore_back_face = true
	);

	//TODO this shouldn't be used by the game developer !Engine only!
	static struct_ray_cast_result ray_cast_editor(
		scene* scene_context,
		glm::vec3 ray_cast_origin,
		glm::vec3 ray_cast_direction,
		bool ignore_back_face = true);

private:
	static void recurse_scene_model_ray_cast(
		struct_ray_cast_result* ray_cast_hit,
		object_3d* object,
		glm::vec3 ray_cast_origin,
		glm::vec3 ray_cast_direction_normalized,
		double length,
		bool ignore_back_face = true
	);

	static void recurse_proximity_check(
		struct_ray_cast_result* result,
		object_3d* object,
		glm::vec3 proximity_center, float radius
	);
};
