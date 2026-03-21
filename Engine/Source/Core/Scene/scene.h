#pragma once

#include <unordered_set>

#include "handle.h"
#include "object_3d.h"
#include "../Editor/global_context.h"
#include "Lighting/point_light.h"
#include "Lighting/direct_light.h"
#include "../../Util/stacked_bb.h"
#include "../CommonDataStructures/collider_intersection.h"
#include "../CommonDataStructures/struct_color_range.h"
#include "../CommonDataStructures/vertex_array_filter.h"
#include "../CommonDataStructures/collision_channel.h"
#include "../CommonDataStructures/surfel_irradiance_information.h"
#include "DebugPrimitives/visual_debug_tools.h"



class camera_3d;
class compute_shader;
class SurfelManagerOctree;
class texture_buffer_object;
class mesh_collider;
class collider_modifier;
class physics_engine;
class sky_box;


class scene_root : public object_3d
{
public:
	scene_root(global_context* global_context, scene* scene);
	int draw_entry_point(render_context* render_context) const;
};


//scene context contains scene specific information
class scene
{
public:
	scene(global_context* global_context, const std::string& name);
	std::vector<point_light*> get_scene_point_lights();
	direct_light* get_scene_direct_light() const;
	void recalculate_at(object_3d* parent);
	void recalculate_from_root();
	object_3d* get_root() const;
	global_context* get_global_context() const;
	physics_engine* get_physics_engine() const;

	stacked_bb* get_bb(collision_channel c) const;

	visual_debug_tools* get_debug_tools() const;


	//render passes
	void draw_scene(render_context* render_context) const;
	void draw_debug_tools(const render_context* render_context) const;
	void custom_pass(render_context* render_context) const;


	void select_object(object_3d* object);
	void deselect();

	void get_colliders_in_bounding_box(struct_bounding_box* bounding_box,
	                                   collision_channel channel, std::vector<collider_modifier*>* result);

	//NOT IMPLEMENTED
	std::vector<glm::vec3>* get_polygons_in_bounding_box(struct_bounding_box* bounding_box) const;

	//NOT IMPLEMENTED
	std::vector<std::tuple<mesh_collider*, std::vector<vertex_array_filter>*>>* get_triangles_in_bounding_box(
		struct_bounding_box* bounding_box) const;

	//handle
	handle* handle() const;
	object_3d* get_selected_object() const;
	bool has_selected_object() const;

	//returns an approximation of the ao radiance_ambient at a given position in world space
	struct_color_range* get_ao_color_at(int samples, glm::vec3 ws_pos) const;


	//register scene objects
	void register_global_light(direct_light* direct_light);
	void register_sky_box(sky_box* skybox);

	//register collider
	void register_collider(collider_modifier* collider);

	//COLLISIONS AND INTERSECTIONS

	void recalculate_collision_channel_bb_hierarchy(collision_channel channel) const;

	//get colliders by collision channel
	std::vector<collider_modifier*> get_colliders(collision_channel collision_channel);
	std::vector<collider_intersection> generate_overlaps_in_channel(collision_channel channel);

	//ray trace in scene (theses always work independent of the bb tree 
	struct_ray_cast_result ray_cast_in_scene_unoptimized(glm::vec3 origin, glm::vec3 direction, float max_distance,
	                                              collision_channel collision_channel);
	struct_ray_cast_result ray_cast_in_scene(glm::vec3 origin, glm::vec3 direction, float max_distance,
	                                  collision_channel collision_channel, object_3d* ignore = nullptr, bool ignore_back_face = true);

	struct_ray_cast_result proximity_check_in_scene(glm::vec3 origin, float max_distance,
	                                         collision_channel collision_channel = VISIBILITY);

	surfel_irradiance_information get_irradiance_information(glm::vec3 pos_ws, glm::vec3 normal_ws, int primary_rays,
	                                                         float disc_radius = 0.0f);
	static glm::vec3 uniformHemisphereSample(glm::vec3 normal);
	static glm::vec2 uniformDiscSample(float radius);
	static glm::vec3 uniformDiscSample_ws(glm::vec3 pos, glm::vec3 normal, float radius);

	SurfelManagerOctree* get_surfel_manager() const;
	void init_surfel_manager(camera_3d* camera_target, const framebuffer_object* surfel_framebuffer);
	
	
	[[nodiscard]] bool has_direct_light() const
	{
		return has_direct_light_;
	}

private:
	std::unordered_set<point_light*> scenePointLights;
	std::vector<collider_modifier*> colliders_;
	SurfelManagerOctree* surfel_manager_ = nullptr;

	std::map<collision_channel, stacked_bb*> scene_bb;
	global_context* global_context_;
	physics_engine* physics_engine_;

	scene_root* scene_root_;

	//ids for engine defined tags
	unsigned int engine_light_point_id_;
	unsigned int engine_collider_id_;

	//name of the scene
	std::string name_;

	bool _has_selected_object = false;
	object_3d* selected_object = nullptr;

	::handle* handle_;

	visual_debug_tools* visual_debug_tools_;

	//direct light
	bool has_direct_light_ = false;
	direct_light* direct_light_ = nullptr;

	//skybox
	bool has_sky_box = false;
	sky_box* sky_box_ = nullptr;

	render_context* light_pass_render_context_;
};

inline SurfelManagerOctree* scene::get_surfel_manager() const
{
	return surfel_manager_;
}
