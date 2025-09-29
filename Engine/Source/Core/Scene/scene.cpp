#include "scene.h"

#include <gtx/string_cast.hpp>

#include "handle.h"
#include "../../Util/bounding_box_helper.h"
#include "Lighting/SkyBox/sky_box.h"
#include "../PhysicsEngine/physics_engine.h"
#include "Modifiers/Implementations/Colliders/mesh_collider.h"
#include "SceneTools/SurfelManagerOctree.h"
#include "../Renderer/Texture/texture_buffer_object.h"

scene_root::scene_root(global_context* global_context, scene* scene): object_3d()
{
	global_context_ = global_context;
	this->scene_ = scene;
}

int scene_root::draw_entry_point(render_context* render_context) const
{
	for (auto& child : children)
	{
		child->draw_(render_context);
	}
	return 1;
}

scene::scene(global_context* global_context, const std::string& name)
{
	global_context_ = global_context;
	physics_engine_ = new physics_engine(this);
	//get ids of engine defined tags
	engine_light_point_id_ = global_context_->tag_manager.get_id_of_tag("ENGINE_LIGHT_POINT");
	engine_collider_id_ = global_context_->tag_manager.get_id_of_tag("ENGINE_COLLIDER");

	for (const auto c : all_collision_channels)
	{
		scene_bb[c] = new stacked_bb(this);
	}

	scene_root_ = new scene_root(global_context, this);
	scene_root_->name = name;
	name_ = name;
	handle_ = new ::handle(this);
	visual_debug_tools_ = new visual_debug_tools(this);
	light_pass_render_context_ = new render_context();
	light_pass_render_context_->light_pass_depth_only_shader = global_context->light_pass_depth_only_shader;
	light_pass_render_context_->pass = render_pass_lighting;
}


direct_light* scene::get_scene_direct_light() const
{
	return direct_light_;
}

void scene::register_collider(collider_modifier* collider)
{
	colliders_.push_back(collider);
	for (auto channel : collider->collision_channels())
	{
		scene_bb[channel]->insert_leaf_node(collider);
	}
}

void scene::recalculate_collision_channel_bb_hierarchy(collision_channel channel) const
{
	scene_bb.at(channel)->recalculate();
}

std::vector<collider_modifier*> scene::get_colliders(collision_channel collision_channel)
{
	std::vector<collider_modifier*> result;
	for (auto& collider : colliders_)
	{
		if (collider->collision_channels().contains(collision_channel))
		{
			result.push_back(collider);
		}
	}
	return result;
}

std::vector<collider_intersection> scene::generate_overlaps_in_channel(collision_channel channel)
{
	const auto colliders = get_colliders(channel);

	const size_t num_colliders = colliders.size();

	std::vector<collider_intersection> result;
	for (size_t i = 0; i < num_colliders; ++i)
	{
		for (size_t j = i + 1; j < num_colliders; ++j)
		{
			// Start from i+1 to avoid duplicate checks
			const auto collider_a = colliders[i];
			const auto collider_b = colliders[j];

			const auto c = collider_b->check_intersection(collider_a);
			if (c.intersected)
			{
				result.emplace_back(collider_intersection(
						c,
						collider_a,
						collider_b)
				);
			}
		}
	}
	return result;
}

struct_ray_cast_result scene::ray_cast_in_scene_unoptimized(glm::vec3 origin, glm::vec3 direction, float max_distance,
                                                     collision_channel collision_channel)
{
	auto start = std::chrono::system_clock::now();

	struct_ray_cast_result result;
	auto temp_result = struct_ray_cast_result();
	double min_distance = std::numeric_limits<double>::max();
	for (auto collider : get_colliders(collision_channel))
	{
		auto bb = collider->get_world_space_bounding_box();
		if (bounding_box_helper::is_in_bounding_box(bb, origin) ||
			bounding_box_helper::ray_axis_aligned_bb_intersection(bb, origin, direction, &temp_result))
		{
			collider->ray_intersection_world_space(origin, direction, max_distance, true, &temp_result);
			if (temp_result.hit && temp_result.distance_from_origin < min_distance)
			{
				min_distance = temp_result.distance_from_origin;
				result = temp_result;
				result.object_3d = collider->get_parent();
			}
		}
	}
	auto end = std::chrono::system_clock::now();

	std::chrono::duration<double> elapsed_seconds = end - start;
	auto time_string = "raycast time:" + std::to_string(elapsed_seconds.count()) + "seconds, hit pos ws: " + (result.hit?glm::to_string(result.hit_world_space).c_str():"no hit") + "\n";
	get_global_context()->logger->print_info(time_string);
	return result;
}

struct_ray_cast_result scene::ray_cast_in_scene(glm::vec3 origin, glm::vec3 direction, float max_distance,
                                         collision_channel collision_channel, object_3d* ignore, bool ignore_back_face)
{
	struct_ray_cast_result result;
	result.distance_from_origin = std::numeric_limits<double>::max();
	auto bb_tree = scene_bb[collision_channel];
	bb_tree->scene_geometry_raycast(origin, direction, &result, max_distance, ignore, ignore_back_face);
	return result;
}

struct_ray_cast_result scene::proximity_check_in_scene(glm::vec3 origin, float max_distance, collision_channel collision_channel)
{
	struct_ray_cast_result result;
	result.distance_from_origin = std::numeric_limits<double>::max();
	auto bb_tree = scene_bb[collision_channel];
	bb_tree->scene_geometry_proximity_check(origin, max_distance, &result);
	return result;
}

surfel_irradiance_information scene::get_irradiance_information(glm::vec3 pos_ws, glm::vec3 normal_ws, int primary_rays,
                                                                float disc_radius)
{
	auto irradiance = surfel_irradiance_information();
	irradiance.pos = pos_ws;
	irradiance.normal = normal_ws;
	
	auto r_n = ray_cast_in_scene(pos_ws + normal_ws * 0.1f, normal_ws, 4000, VISIBILITY, nullptr, false);
	if (r_n.hit && r_n.hit_back_face)
	{
		get_debug_tools()->draw_debug_line(pos_ws, r_n.hit_world_space,{1,0,0},10.0f);
		irradiance.inside_wall = true;
		irradiance.color = {0,0,0};
		return irradiance;
	}
	
	float ambient_hits = 0;
	for (int i = 0; i < primary_rays; i++)
	{
		auto d = uniformHemisphereSample(normal_ws);
		auto ray_start_pos = disc_radius > 0 ? uniformDiscSample_ws(pos_ws, normal_ws, disc_radius) : pos_ws;
		auto r = ray_cast_in_scene(ray_start_pos + normal_ws * 0.1f, d, 4000, VISIBILITY);
		//get_debug_tools()->draw_debug_line(ray_start_pos + normal_ws * 0.1f, r.hit_world_space,{0,1,0},1.0f);

		ambient_hits+= (r.hit) ? 0.0 : 1.0/static_cast<float>(primary_rays);
 	}
	
	irradiance.color+=ambient_hits * glm::vec3(1.0, 1.0, 1.0);
	return irradiance;
}

glm::vec3 scene::uniformHemisphereSample(glm::vec3 normal)
{
	float u1 = static_cast<float>(rand()) / RAND_MAX; // Random value in [0,1]
	float u2 = static_cast<float>(rand()) / RAND_MAX;

	float theta = acos(1 - u1);
	float phi = 2.0f * glm::pi<float>() * u2;

	glm::vec3 vector_local = {
		sin(theta) * cos(phi),
		sin(theta) * sin(phi),
		cos(theta)
	};

	float Tx, Ty, Tz;
	if (fabs(normal.x) > fabs(normal.z))
	{
		// Choose a tangent that is not parallel to N
		Tx = -normal.y;
		Ty = normal.x;
		Tz = 0;
	}
	else
	{
		Tx = 0;
		Ty = -normal.z;
		Tz = normal.y;
	}

	// Normalize tangent
	float lenT = sqrt(Tx * Tx + Ty * Ty + Tz * Tz);
	Tx /= lenT;
	Ty /= lenT;
	Tz /= lenT;

	// Compute bitangent B = N x T
	float Bx = normal.y * Tz - normal.z * Ty;
	float By = normal.z * Tx - normal.x * Tz;
	float Bz = normal.x * Ty - normal.y * Tx;

	// Transform sampled vector to world space
	return {
		vector_local.x * Tx + vector_local.y * Bx + vector_local.z * normal.x,
		vector_local.x * Ty + vector_local.y * By + vector_local.z * normal.y,
		vector_local.x * Tz + vector_local.y * Bz + vector_local.z * normal.z
	};
}

//from https://stackoverflow.com/questions/5837572/generate-a-random-point-within-a-circle-uniformly
glm::vec2 scene::uniformDiscSample(float radius)
{
	float u1 = static_cast<float>(rand()) / RAND_MAX;
	float u2 = static_cast<float>(rand()) / RAND_MAX;
	auto r = radius * sqrt(u1);
	auto theta = u2 * 2 * glm::pi<float>();
	return{r * cos(theta), r * sin(theta)};
}

//
glm::vec3 scene::uniformDiscSample_ws(glm::vec3 pos, glm::vec3 normal, float radius)
{
	glm::vec3 helper = (fabs(normal.x) > fabs(normal.z)) ? glm::vec3(0, 0, 1) : glm::vec3(1, 0, 0);
	auto tangent = glm::normalize(glm::cross(helper, normal));
	auto bitangent = glm::cross(normal, tangent);
	auto pos_on_disc = uniformDiscSample(radius);
	return pos + tangent * pos_on_disc.x + bitangent * pos_on_disc.y;
}

void scene::init_surfel_manager(camera_3d* camera_target, const framebuffer_object* surfel_framebuffer)
{
	surfel_manager_ = new SurfelManagerOctree(this);
	surfel_manager_->register_scene_data(camera_target, surfel_framebuffer);
}


void scene::recalculate_at(object_3d* parent)
{
	//sort objets by their tag
	if (parent->has_tag(engine_light_point_id_))
	{
		this->scenePointLights.insert(dynamic_cast<point_light*>(parent));
	}

	const auto children = parent->get_children();
	for (object_3d* child : children)
	{
		this->recalculate_at(child);
	}
}

void scene::recalculate_from_root()
{
	recalculate_at(scene_root_);
	for (const auto c : all_collision_channels)
	{
		recalculate_collision_channel_bb_hierarchy(c);
	}
}


void scene::deselect()
{
	if (!_has_selected_object) { return; }
	_has_selected_object = false;
	this->selected_object = nullptr;
	handle_->detach();
}

void scene::select_object(object_3d* object)
{
	handle_->attach_to_object(object);
	_has_selected_object = true;
	this->selected_object = object;
}

handle* scene::handle() const
{
	return handle_;
}

object_3d* scene::get_selected_object() const
{
	return selected_object;
}

bool scene::has_selected_object() const
{
	return _has_selected_object;
}

struct_color_range* scene::get_ao_color_at(int samples, glm::vec3 ws_pos) const
{
	return sky_box_->get_sky_box_ao_color_range();
}

void scene::register_global_light(direct_light* direct_light)
{
	if (direct_light_ != nullptr)
	{
		std::cerr << "Scene already has a direct light\n";
		return;
	}
	has_direct_light_ = true;
	direct_light_ = direct_light;
}

void scene::register_sky_box(sky_box* skybox)
{
	if (direct_light_ != nullptr)
	{
		std::cerr << "Scene already has a skybox light\n";
		return;
	}
	has_sky_box = true;
	sky_box_ = skybox;
}

object_3d* scene::get_root() const
{
	return scene_root_;
}

global_context* scene::get_global_context() const
{
	return global_context_;
}

physics_engine* scene::get_physics_engine() const
{
	return physics_engine_;
}

stacked_bb* scene::get_bb(collision_channel c) const
{
	return scene_bb.at(c);
}

visual_debug_tools* scene::get_debug_tools() const
{
	return visual_debug_tools_;
}

void scene::draw_scene(render_context* render_context) const
{
	scene_root_->draw_entry_point(render_context);
}

void scene::draw_debug_tools(const render_context* render_context) const
{
	visual_debug_tools_->draw_debug_tools(render_context->deltaTime);
}

void scene::light_pass(camera* current_camera) const
{
	//direct light
	if (has_direct_light_)
	{
		direct_light_->set_light_center_position(*current_camera->getWorldPosition());
		direct_light_->render_to_light_map();
		light_pass_render_context_->light = direct_light_;
		light_pass_render_context_->camera = current_camera;
		scene_root_->draw_entry_point(light_pass_render_context_);
		direct_light_->light_map()->generate_mip_map();
	}
}

void scene::get_colliders_in_bounding_box(struct_bounding_box* bounding_box, collision_channel channel,
                                          std::vector<collider_modifier*>* result)
{
	for (auto element : get_colliders(channel))
	{
		if (bounding_box_helper::are_overlapping(element->get_world_space_bounding_box(), bounding_box))
		{
			result->push_back(element);
		}
	}
}


std::vector<glm::vec3>* scene::get_polygons_in_bounding_box(struct_bounding_box* bounding_box) const
{
	std::cout << "Scene::get_polygons_in_bounding_box is not implemented \n" << std::endl;
	return nullptr;
	// auto out = new std::vector<glm::vec3>;
	// std::vector<Collider*> colliders_in_bb = *get_colliders_in_bounding_box(bounding_box, TODO);
	// for (Collider* c : colliders_in_bb)
	// {
	// 	if (c->get_collider_type() == 1) // collider is a mesh collider
	// 	{
	// 		auto c_m = dynamic_cast<MeshCollider*>(c);
	// 		for (auto vertex_array : *c_m->get_vertex_arrays()) //get vertices of mesh collider
	// 		{
	// 			for (unsigned int i = 0; i < vertex_array->indices->size(); i += 3) //check every polygon if in bb
	// 			{
	// 				glm::vec3 v_0_ws = c_m->transform_vertex_to_world_space(
	// 					vertex_array->vertices->at(vertex_array->indices->at(i)).position);
	// 				glm::vec3 v_1_ws = c_m->transform_vertex_to_world_space(
	// 					vertex_array->vertices->at(vertex_array->indices->at(i + 1)).position);
	// 				glm::vec3 v_2_ws = c_m->transform_vertex_to_world_space(
	// 					vertex_array->vertices->at(vertex_array->indices->at(i + 2)).position);
	//
	// 				if (BoundingBoxHelper::intersects_polygon(bounding_box, v_0_ws, v_1_ws, v_2_ws))
	// 				{
	// 					out->push_back(v_0_ws);
	// 					out->push_back(v_1_ws);
	// 					out->push_back(v_2_ws);
	// 				}
	//
	// 				//check if this vertex is in bounding box
	// 			}
	// 		}
	// 	}
	// }
	//
	// return out;
}

std::vector<std::tuple<mesh_collider*, std::vector<vertex_array_filter>*>>* scene::get_triangles_in_bounding_box(
	struct_bounding_box* bounding_box) const
{
	std::cout << "Scene::get_triangles_in_bounding_box is not implemented \n" << std::endl;
	return nullptr;
	//
	// auto out = new std::vector<std::tuple<MeshCollider*, std::vector<vertex_array_filter>*>>;
	// std::vector<Collider*> colliders_in_bb = *get_colliders_in_bounding_box(bounding_box, TODO);
	// for (Collider* c : colliders_in_bb)
	// {
	// 	if (c->get_collider_type() == 1) // collider is a mesh collider
	// 	{
	// 		auto c_m = dynamic_cast<MeshCollider*>(c);
	// 		auto v_f_array = new std::vector<vertex_array_filter>;
	// 		for (int i = 0; i < c_m->get_vertex_arrays()->size(); i++) //get vertices of mesh collider
	// 		{
	// 			auto vertex_array = c_m->get_vertex_arrays()->at(i);
	// 			auto v_f = new vertex_array_filter;
	// 			for (unsigned int i = 0; i < vertex_array->indices->size(); i += 3) //check every polygon if in bb
	// 			{
	// 				glm::vec3 v_0_ws = c_m->transform_vertex_to_world_space(
	// 					vertex_array->vertices->at(vertex_array->indices->at(i)).position);
	// 				glm::vec3 v_1_ws = c_m->transform_vertex_to_world_space(
	// 					vertex_array->vertices->at(vertex_array->indices->at(i + 1)).position);
	// 				glm::vec3 v_2_ws = c_m->transform_vertex_to_world_space(
	// 					vertex_array->vertices->at(vertex_array->indices->at(i + 2)).position);
	//
	// 				if (BoundingBoxHelper::intersects_polygon(bounding_box, v_0_ws, v_1_ws, v_2_ws))
	// 				{
	// 					v_f->indices.push_back(i);
	// 				}
	//
	// 				//check if this vertex is in bounding box
	// 			}
	// 			if (!v_f->indices.empty())
	// 			{
	// 				v_f->vertex_array_id = i;
	// 				v_f_array->emplace_back(*v_f);
	// 			}
	// 		}
	// 		if (!v_f_array->empty())
	// 		{
	// 			auto temp = std::make_tuple(c_m, v_f_array);
	// 			out->emplace_back(temp);
	// 		}
	// 	}
	// }
	//
	// return out;
}
