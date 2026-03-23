#include "handle.h"

#include "scene.h"
#include "../../Util/ray_intersection_helper.h"
#include "../../Core/CommonDataStructures/struct_intersection.h"
#include "../../Core/CommonDataStructures/struct_ray_cast_result.h"
#include "../Scene/Modifiers/Implementations/Colliders/collider_modifier.h"

handle::handle(scene* scene): object_3d(scene->get_root())
{
	//load handler models
	auto engine_handler_arrow_model = load_model("EngineContent/Arrow.fbx");
	engine_handler_arrow_model->initializeVertexArrays();

	//load handler shader
	auto* handler_red = new shader_program();
	handler_red->loadFromFile("EngineContent/Shader/HandlerRed.glsl");
	handler_red->compile_shader();

	auto* handler_green = new shader_program();
	handler_green->loadFromFile("EngineContent/Shader/HandlerGreen.glsl");
	handler_green->compile_shader();

	auto* handler_blue = new shader_program();
	handler_blue->loadFromFile("EngineContent/Shader/HandlerBlue.glsl");
	handler_blue->compile_shader();

	arrow_x = new mesh_3d(this, engine_handler_arrow_model);
	arrow_x->set_material(handler_red);
	arrow_x->set_rotation_local_degrees(0, 90, 0);

	arrow_y = new mesh_3d(this, engine_handler_arrow_model);
	arrow_y->set_material(handler_green);
	arrow_y->set_rotation_local_degrees(-90, 0, 0);

	arrow_z = new mesh_3d(this, engine_handler_arrow_model);
	arrow_z->set_material(handler_blue);

	arrow_x_collider_ = dynamic_cast<collider_modifier*>(arrow_x->get_modifiers_by_id(100)[0]);
	arrow_y_collider_ = dynamic_cast<collider_modifier*>(arrow_y->get_modifiers_by_id(100)[0]);
	arrow_z_collider_ = dynamic_cast<collider_modifier*>(arrow_z->get_modifiers_by_id(100)[0]);

	arrow_x_collider_->remove_collision_channel(VISIBILITY);
	arrow_y_collider_->remove_collision_channel(VISIBILITY);
	arrow_z_collider_->remove_collision_channel(VISIBILITY);

	detach();

	IGNORE_IN_SCENE_TREE_VIEW = true;
}

void handle::attach_to_object(object_3d* object_3d)
{
	visible = true;
	attached_ = true;
	attached_object_3d_ = object_3d;
	this->set_position_local(object_3d->get_world_position());
	last_pos_ = object_3d->get_world_position();
}

void handle::detach()
{
	visible = false;
	attached_ = false;
	attached_object_3d_ = nullptr;
	handler_status = not_transforming;
}

bool handle::is_attached() const
{
	return attached_;
}

bool handle::is_moving_coord() const
{
	return handler_status != not_transforming;
}

void handle::editor_click_handle(glm::vec3 camera_pos, glm::vec3 ray_direction)
{
	auto cast_hit = struct_ray_cast_result();
	arrow_x_collider_->ray_intersection_world_space(camera_pos, ray_direction, 100000.0, true, &cast_hit);
	if (cast_hit.hit)
	{
		handler_status = move_global_x;
		offset_ = glm::vec3(cast_hit.hit_local.z, 0, 0);
		return;
	}

	arrow_y_collider_->ray_intersection_world_space(camera_pos, ray_direction, 100000.0, true, &cast_hit);
	if (cast_hit.hit)
	{
		handler_status = move_global_y;
		offset_ = glm::vec3(0, cast_hit.hit_local.z, 0);
		return;
	}


	arrow_z_collider_->ray_intersection_world_space(camera_pos, ray_direction, 100000.0, true, &cast_hit);
	if (cast_hit.hit)
	{
		handler_status = move_global_z;
		offset_ = glm::vec3(0, 0, cast_hit.hit_local.z);
	}
}

void handle::editor_release_handle()
{
	handler_status = not_transforming;
}

void handle::editor_move_handle(glm::vec3 camera_pos, glm::vec3 ray_direction)
{
	auto intersection = struct_intersection();

	switch (handler_status)
	{
	case not_transforming:
		return;
	case move_global_x:
		ray_intersection_helper::ray_plane_intersection(&intersection, camera_pos, ray_direction,
		                                              attached_object_3d_->get_world_position(), vec_z);
		if (intersection.intersected)
		{
			auto current_object_pos = attached_object_3d_->get_world_position();
			current_object_pos.x = intersection.collision_point.x;
			auto pos = current_object_pos - offset_;
			attached_object_3d_->set_position_global(pos);
			this->set_position_global(pos);
		}
		return;
	case move_global_y:
		ray_intersection_helper::ray_plane_intersection(&intersection, camera_pos, ray_direction,
		                                              attached_object_3d_->get_world_position(), vec_z);
		if (intersection.intersected)
		{
			auto current_object_pos = attached_object_3d_->get_world_position();
			current_object_pos.y = intersection.collision_point.y;
			auto pos = current_object_pos - offset_;

			attached_object_3d_->set_position_global(pos);
			this->set_position_global(pos);
		}
		return;
	case move_global_z:
		ray_intersection_helper::ray_plane_intersection(&intersection, camera_pos, ray_direction,
		                                              attached_object_3d_->get_world_position(), vec_x);
		if (intersection.intersected)
		{
			auto current_object_pos = attached_object_3d_->get_world_position();
			current_object_pos.z = intersection.collision_point.z;
			auto pos = current_object_pos - offset_;

			attached_object_3d_->set_position_global(pos);
			this->set_position_global(pos);
		}
	}
}
