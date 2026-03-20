#pragma once
#include <set>

#include "../../../../../Core/CommonDataStructures/collision_channel.h"
#include "../../../../../Core/CommonDataStructures/struct_intersection.h"
#include "../../../../../Core/CommonDataStructures/struct_ray_cast_result.h"
#include "../../../../../Util/ray_intersection_helper.h"

class mesh_collider;
class rigid_body;
class box_collider;
class physics_engine;

class collider_modifier : public modifier
{
public:
	void draw_gui() override;
	explicit collider_modifier(object_3d* parent_game_object_3d, collision_channel default_channel = VISIBILITY);
	rigid_body* associated_rigid_body;
	static int MODIFIER_ID;
	int get_id() const override { return MODIFIER_ID; }

	bool debug_draw_axis_aligned_bounding_box = false;
	void on_parent_recalculate_transforms() override;
	void on_parent_draw() override;

	virtual struct_intersection check_intersection(collider_modifier* other) = 0;
	virtual struct_intersection check_intersection_with(box_collider* box) = 0;
	virtual struct_intersection check_intersection_with(mesh_collider* mesh) = 0;
	virtual void scatter_points_on_surface(std::vector<vertex>* points, float points_per_square_meter) = 0;

	virtual void is_in_proximity(glm::vec3 center_ws, float radius, struct_ray_cast_result* result) = 0;
	struct_ray_cast_result* is_in_proximity(glm::vec3 center_ws, float radius);

	virtual glm::vec3 get_center_of_mass_local() = 0;


	glm::vec3 get_collider_center_ws() const;

	void calculate_world_space_bounding_box();

	void ray_intersection_world_space(glm::vec3 ray_origin_ws, glm::vec3 ray_direction_ws, float ray_length,
	                                  bool ignore_back_face,
	                                  struct_ray_cast_result* ray_cast_result_out);

	virtual void ray_intersection_local_space(glm::vec3 ray_origin_ls, glm::vec3 ray_direction_ls, float ray_length,
	                                          bool ignore_back_face,
	                                          struct_ray_cast_result* ray_cast_result_out) = 0;

	rigid_body* get_associated_rigid_body() const;


	//collision channels
	[[nodiscard]] std::set<collision_channel>& collision_channels();
	bool remove_collision_channel(collision_channel channel);
	void add_collision_channel(collision_channel channel);

	struct_bounding_box* get_world_space_bounding_box();

protected:
	virtual struct_bounding_box calculate_world_space_bounding_box_internal_() = 0;
	struct_bounding_box current_world_space_bounding_box_ = {};
	std::set<collision_channel> collision_channels_;
};
