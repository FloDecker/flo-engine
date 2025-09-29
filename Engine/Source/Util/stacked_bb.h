#pragma once
#include <vec3.hpp>

#include "../Core/CommonDataStructures/struct_bounding_box.h"
#include "../Core/CommonDataStructures/struct_ray_cast_result.h"

//ray trace acceleration structures

//if child_0 = -1 -> child_1 indicates the position of the found collider in the sceneColliders array


class scene;
class collider_modifier;

struct kd_tree_element
{
	int child_0;
	int child_1;
	struct_bounding_box bb;
};

class stacked_bb
{
public:
	explicit stacked_bb(scene* scene, std::vector<collider_modifier*> leafs);
	stacked_bb(scene* scene);

	void insert_leaf_node(collider_modifier* leaf);
	bool contains_leaf_node(const collider_modifier* leaf) const;

	void recalculate();
	kd_tree_element* get_scene_bb_entry_element() const;
	kd_tree_element* get_scene_bb_element(unsigned int id) const;
	collider_modifier* get_scene_bb_element_leaf(const kd_tree_element* leaf_node) const;
	static bool is_bb_element_leaf_node(const kd_tree_element* leaf_node);

	//traversal functions

	void scene_geometry_proximity_check(
		const glm::vec3& proximity_center,
		float radius, struct_ray_cast_result* result
	);

	void scene_geometry_raycast(const glm::vec3& ray_start, const glm::vec3& ray_direction, struct_ray_cast_result* result, float ray_length, object_3d* ignore = nullptr, bool
	                            ignore_back_face = true);

private:
	void calculate_scene_tree();

	scene* scene_;

	void recurse_proximity_check_bb_tree(
		const kd_tree_element* bb_to_check, const glm::vec3& proximity_center,
		float radius, struct_ray_cast_result* result
	);

	void recursive_scene_geometry_raycast(const ::kd_tree_element* bb_to_check, const glm::vec3& ray_start,
	                                      const glm::vec3& ray_direction, struct_ray_cast_result* result, float ray_length, object_3d* ignore, bool ignore_back_face =
		                                      true);


	kd_tree_element* axis_aligned_bb_tree_ = nullptr;
	int scene_bb_entry_id_ = -1;
	std::vector<collider_modifier*> leaf_nodes_;
};
