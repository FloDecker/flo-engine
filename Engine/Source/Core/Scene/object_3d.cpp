#include <iostream>
#include "object_3d.h"

#include "imgui.h"
#define GLM_ENABLE_EXPERIMENTAL
#include "gtx/string_cast.hpp"
#include "scene.h"


object_3d::object_3d(object_3d* parent)
{
	this->parent = parent;
	this->scene_ = parent->scene_;
	this->global_context_ = parent->global_context_;
	parent->children_.push_back(this);
}

object_3d::object_3d()
{
	this->parent = nullptr;
	this->scene_ = nullptr;
	this->global_context_ = nullptr;
}

void object_3d::deallocate()
{
	on_destroy();
	for (const auto child: children_)
	{
		child->deallocate();
	}
	delete this;
}

int object_3d::draw_(struct render_context* parentRenderContext)
{
	//set global  uniforms
	render_context_ = parentRenderContext;
	if (!visible) return 0;
	if (parentRenderContext->pass == render_pass_lighting)
	{
		this->draw_self_shadow_pass();
	}
	else if (parentRenderContext->pass == render_pass_custom)
	{
		this->draw_self_custom_pass(parentRenderContext->custom_shader);
	}
	else
	{
		this->draw_self();
	}

	for (const auto& m : modifiers_) {
		m->on_parent_draw();
	}
	
	for (auto& child : children_)
	{
		child->draw_(parentRenderContext);
	}
	return 1;
}

void object_3d::addChild(object_3d* child)
{
	printf("Add child is not implemented!!");
	//if (child->parent)
	//{
	//    std::cerr << "Child already has parent" << std::endl;
	//    //TODO: allow reparenting
	//    return;
	//}
	//
	////TODO : maybe there is a more elegant solution for this
	//auto pos_global = child->getWorldPosition();
	//this->children.push_back(child);
	//child->parent = this;
	//child->set_position_global(pos_global);
}

object_3d* object_3d::get_parent() const
{
	return parent;
}

void object_3d::on_destroy()
{
}

int object_3d::draw_self()
{
	return 0;
}

int object_3d::draw_self_shadow_pass()
{
	return 0;
}

int object_3d::draw_self_custom_pass(shader_program* shader_program)
{
	return 0;
}

void object_3d::on_transform_changed()
{
}

//getter

glm::mat4 object_3d::get_global_transform()
{
	return transform_global_;
}

glm::mat4 object_3d::get_global_transform_inverse()
{
	return global_transform_inverse_;
}

glm::mat3 object_3d::get_global_rotation_matrix() const
{
	auto m_rot = glm::mat3(transform_local_);
	m_rot[0] = normalize(m_rot[0]);
	m_rot[1] = normalize(m_rot[1]);
	m_rot[2] = normalize(m_rot[2]);
	return m_rot;
}


glm::vec3 object_3d::get_world_position()
{
	glm::vec4 temp = transform_global_ * glm::vec4(0, 0, 0, 1);
	return {temp.x, temp.y, temp.z};
}

glm::vec3 object_3d::get_local_rotation()
{
	//auto a = glm::eulerAngles(rotation_quat_);
	//return glm::vec3(glm::pitch(rotation_quat_), glm::yaw(rotation_quat_), glm::roll(rotation_quat_));
	//return a;
	//auto v_x = glm::vec3(0, 0, 1);
	//printf(glm::to_string(rotation_quat_ * v_x).c_str());
	//printf("roll: %f", glm::roll(rotation_quat_));
	return rotation_;
}


glm::vec3 object_3d::get_local_rotation_degrees()
{
	return degrees(get_local_rotation());
}

glm::vec3 object_3d::get_forward_vector()
{
	glm::vec4 temp = transform_global_ * glm::vec4(forward_vector_local_, 0);
	return normalize(glm::vec3(temp.x, temp.y, temp.z));
}

glm::vec3 object_3d::get_right_vector()
{
	glm::vec4 temp = transform_global_ * glm::vec4(right_vector_local_, 0);
	return normalize(glm::vec3(temp.x, temp.y, temp.z));
}

glm::vec3 object_3d::get_scale()
{
	return scale_;
}

glm::quat object_3d::get_quaternion_rotation() const
{
	return rotation_quat_;
}

scene* object_3d::get_scene() const
{
	return scene_;
}

std::vector<object_3d*>& object_3d::get_children()
{
	return children_;
}

object_3d* object_3d::get_child_by_tag(std::string* tag)
{
	for (auto child : children_)
	{
		if (child->has_tag(*tag)) return child;
	}
	return nullptr;
}

void object_3d::ui_get_scene_structure_recursively(ImGuiTreeNodeFlags flags)
{
	if (IGNORE_IN_SCENE_TREE_VIEW) return;

	
	bool node_open = ImGui::TreeNodeEx(
		this->name.empty() ? "..." : this->name.c_str(),
		this == scene_->get_selected_object() ? flags |= ImGuiTreeNodeFlags_Selected : flags);
	
	if (ImGui::IsItemClicked() && !ImGui::IsItemToggledOpen())
	{
		scene_->select_object(this);
	}

	
	if (node_open)
	{
		for (auto& child : this->children_)
		{
			child->ui_get_scene_structure_recursively(flags);
		}
		ImGui::TreePop();
	}
	
}

void object_3d::draw_object_specific_ui()
{
}

object_3d::~object_3d()
{
}

//setter for transform


void object_3d::set_position_local(float x, float y, float z)
{
	set_position_local(glm::vec3(x, y, z));
}

void object_3d::move_local(glm::vec3 movement_vector)
{
	set_position_local(position_ + movement_vector);
}

void object_3d::set_position_local(glm::vec3 pos)
{
	position_ = pos;
	recalculate_local_transform();
}

void object_3d::set_rotation_local(float x, float y, float z)
{
	set_rotation_local(glm::vec3(x, y, z));
}

void object_3d::set_rotation_local(glm::quat quat)
{
	this->rotation_quat_ = normalize(quat);
	recalculate_local_transform();
}

void object_3d::set_rotation_local_degrees(glm::vec3 rotation)
{
	set_rotation_local(radians(rotation));
}

void object_3d::set_rotation_local_degrees(float x, float y, float z)
{
	set_rotation_local_degrees(glm::vec3(x, y, z));
}

void object_3d::look_at_local(glm::vec3 pos_local_space)
{
	this->set_rotation_local(quatLookAt(normalize(position_ - pos_local_space), vec_y));
}

void object_3d::set_rotation_local(glm::vec3 rotation)
{
	rotation.x = glm::clamp(rotation.x, -glm::pi<float>() / 2.0f, glm::pi<float>() / 2.0f);
	// Y
	auto q_y = angle_utils::vector_rotation_to_quat(vec_y, rotation.y);
	// X
	auto q_x = angle_utils::vector_rotation_to_quat(vec_x, rotation.x);
	// Z
	auto q_z = angle_utils::vector_rotation_to_quat(vec_z, rotation.z);

	this->rotation_ = rotation;
	this->rotation_quat_ = q_y * q_x * q_z;
	//printf("[%f %f %f] -> [%f %f %f]\n", rotation.x, rotation.y, rotation.z, a.x, a.y, a.z);

	recalculate_local_transform();
}

void object_3d::set_scale(float scale)
{
	set_scale(glm::vec3(scale));
}

void object_3d::set_scale(float x, float y, float z)
{
	set_scale(glm::vec3(x, y, z));
}

void object_3d::set_scale(glm::vec3 scale)
{
	scale_ = scale;
	recalculate_local_transform();
}

void object_3d::set_position_global(const glm::vec3& pos)
{
	const auto transform_inverse = inverse(parent->get_global_transform());
	const auto pos_new = transform_inverse * glm::vec4(pos, 1);
	set_position_local(glm::vec3(pos_new));
}

void object_3d::set_position_global(float x, float y, float z)
{
	set_position_global(glm::vec3(x, y, z));
}

//TODO : this can be optimized a lot
void object_3d::move_global(float x, float y, float z)
{
	move_global(glm::vec3(x, y, z));
}

void object_3d::move_global(const glm::vec3& movement_vector)
{
	const auto transform_inverse = inverse(parent->get_global_transform());
	move_local(transform_inverse * glm::vec4(movement_vector, 0));
}


void object_3d::add_modifier(std::unique_ptr<modifier> m)
{
	this->modifiers_.push_back(std::move(m));
}

void object_3d::draw_modifier_ui() const
{
	for (const auto& modifier : modifiers_)
	{
		modifier->draw_gui();
	}
}

std::vector<modifier*> object_3d::get_modifiers_by_id(const int id) const
{
	auto result = std::vector<modifier*>();
	for (const auto& modifier : modifiers_)
	{
		if (modifier->get_id() == id)
		{
			result.push_back(modifier.get());
		}
	}
	return result;
}

glm::vec3 object_3d::transform_vertex_to_world_space(const glm::vec3& vertex_in_local_space) const
{
	return transform_global_ * glm::vec4(vertex_in_local_space, 1);
}

glm::vec3 object_3d::transform_vector_to_world_space(const glm::vec3& vector_in_local_space) const
{
	return transform_global_ * glm::vec4(vector_in_local_space, 0);
}


glm::vec3 object_3d::transform_position_to_local_space(const glm::vec3& vertex_in_world_space)
{
	glm::vec4 ray_cast_origin_vec4_local = get_global_transform_inverse() * glm::vec4(vertex_in_world_space, 1);
	return glm::vec3(ray_cast_origin_vec4_local);
}

glm::vec3 object_3d::transform_vector_to_local_space(const glm::vec3& vector_in_world_space)
{
	glm::vec4 ray_cast_origin_vec4_local = get_global_transform_inverse() * glm::vec4(vector_in_world_space, 0);
	return glm::vec3(ray_cast_origin_vec4_local);
}


void object_3d::recalculate_local_transform()
{
	transform_local_ = glm::mat4(1.0f);

	//apply scale
	transform_local_ = translate(transform_local_, position_);

	transform_local_ = transform_local_ * toMat4(rotation_quat_);

	transform_local_ = scale(transform_local_, scale_);

	//apply transform

	//apply rotation
	//transformLocal = glm::rotate(transformLocal, rotation_.y, vec_y);
	//transformLocal = glm::rotate(transformLocal, rotation_.x, vec_x);
	//transformLocal = glm::rotate(transformLocal, rotation_.z, vec_z);

	this->recalculate_global_transform();
}

void object_3d::recalculate_global_transform()
{
	this->transform_global_ = (parent) ? parent->transform_global_ * this->transform_local_ : this->transform_local_;
	this->global_transform_inverse_ = inverse(this->transform_global_);
	for (auto child : this->children_)
	{
		child->recalculate_global_transform();
	}
	for (const auto& m : modifiers_)
	{
		m->on_parent_recalculate_transforms();
	}
	on_transform_changed();
}


//tags

void object_3d::destroy()
{
	deallocate();
}

void object_3d::add_tag(std::string tag)
{
	auto tag_id = scene_->get_global_context()->tag_manager.get_id_of_tag(tag);
	if (tag_id < 0)
	{
		std::cout << "tag: " << tag.c_str() << " cant be added since its not part of the Tagmanager";
		return;
	}

	tags_.push_back(tag_id);
}

void object_3d::remove_tag(std::string tag)
{
	unsigned int tag_id = scene_->get_global_context()->tag_manager.get_id_of_tag(tag);
	if (tag_id < 0)
	{
		std::cout << "tag: " << tag.c_str() << " cant be removed since its not part of the Tagmanager";
		return;
	}
	if (!has_tag(tag_id))
	{
		std::cout << "tag: " << tag.c_str() << " this object (" << name << ") doesn't contain tag" << tag.c_str();
		return;
	}
	for (int i = 0; i < tags_.size(); i++)
	{
		if (tags_[i] == tag_id)
		{
			tags_.erase(tags_.begin() + i);
			return;
		}
	}
}

bool object_3d::has_tag(const unsigned tag_id) const
{
	for (const auto tag : tags_)
	{
		if (tag == tag_id)
		{
			return true;
		}
	}
	return false;
}

bool object_3d::has_tag(const std::string& tag) const
{
	const auto id = scene_->get_global_context()->tag_manager.get_id_of_tag(tag);
	if (id < 0)
	{
		return false;
	}

	return has_tag(id);
}
