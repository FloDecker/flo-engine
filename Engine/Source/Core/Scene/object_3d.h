#pragma once
#include <glm.hpp>

#include <string>
#include <detail/type_quat.hpp>

#include "imgui.h"
#include "vector"
#include "../Editor/global_context.h"
#include "../Renderer/render_context.h"
#include "Modifiers/modifier.h"

#define GLM_ENABLE_EXPERIMENTAL
#include <gtx/quaternion.hpp>
#include "../../Util/angle_utils.h"

//Forward declaration
class scene;

constexpr auto vec_x = glm::vec3(1, 0, 0);
constexpr auto vec_y = glm::vec3(0, 1, 0);
constexpr auto vec_z = glm::vec3(0, 0, 1);

constexpr auto vec_x_w_vector = glm::vec4(1, 0, 0, 0);
constexpr auto vec_y_w_vector = glm::vec4(0, 1, 0, 0);
constexpr auto vec_z_w_vector = glm::vec4(0, 0, 1, 0);

constexpr auto vec_x_w_point = glm::vec4(1, 0, 0, 1);
constexpr auto vec_y_w_point = glm::vec4(0, 1, 0, 1);
constexpr auto vec_z_w_point = glm::vec4(0, 0, 1, 1);


//an object is the most basic type in a Scene

class object_3d
{
	friend class scene_root;

	object_3d(); //friend class SceneRoot overwrites this since it's the only Object3D without parent
	std::vector<unsigned int> tags_; //tags associated with this object
	std::vector<std::unique_ptr<modifier>> modifiers_ = std::vector<std::unique_ptr<modifier>>(); //modifiers of this game object
	//transforms
	glm::vec3 rotation_ = {0.0, 0.0, 0.0};
	glm::quat rotation_quat_ = glm::identity<glm::quat>();
	glm::vec3 position_ = {0.0, 0.0, 0.0};
	glm::vec3 scale_ = {1.0, 1.0, 1.0};

	//hierarchy
	std::vector<object_3d*> children_;
	object_3d* parent = nullptr;
	
	void deallocate();
	

	glm::mat4 global_transform_inverse_ = glm::identity<glm::mat4>();


	int draw_(struct render_context* parentRenderContext);
	void recalculate_local_transform(); //should be called after changing location / scale / rotation
	void recalculate_global_transform();
	//called after recalculating local transform and calls child transform recalculation

	glm::vec3 transform_angles_engine_to_quat(glm::vec3 angles);
	glm::vec3 transform_angles_glm_to_engine(glm::vec3 angles);

public:
	object_3d(object_3d* parent);
	bool visible = true;
	std::string name;

	
	/**
	 * use this to destroy the object and its children
	 */
	void destroy();

	//TAGS
	void add_tag(std::string tag);
	void remove_tag(std::string tag);
	bool has_tag(unsigned int tag_id) const;
	bool has_tag(const std::string& tag) const;

	// transform local //
	void set_position_local(glm::vec3 pos);
	void set_position_local(float x, float y, float z);

	void move_local(glm::vec3 movement_vector);

	void set_rotation_local(glm::vec3 rotation);
	void set_rotation_local(float x, float y, float z);
	void set_rotation_local(glm::quat quat);

	void set_rotation_local_degrees(glm::vec3 rotation);
	void set_rotation_local_degrees(float x, float y, float z);
	void look_at_local(glm::vec3 pos_local_space);

	void set_scale(float scale);
	void set_scale(float x, float y, float z);
	void set_scale(glm::vec3 scale);


	//transform global
	void set_position_global(const glm::vec3& pos);
	void set_position_global(float x, float y, float z);
	void move_global(const glm::vec3& pos);
	void move_global(float x, float y, float z);

	//Modifiers
	void add_modifier(std::unique_ptr<modifier> m);
	void draw_modifier_ui() const;
	std::vector<modifier*> get_modifiers_by_id(int id) const;
	//TODO: make modifiers removable

	//Transform Helper

	//takes a vertex defined in the objects local space and returns the world space coordinates of it
	glm::vec3 transform_vertex_to_world_space(const glm::vec3& vertex_in_local_space) const;
	glm::vec3 transform_position_to_local_space(const glm::vec3& vertex_in_world_space);
	glm::vec3 transform_vector_to_local_space(const glm::vec3& vector_in_world_space);
	glm::vec3 transform_vector_to_world_space(const glm::vec3& vector_in_local_space) const;

	//Getter
	glm::mat4 get_global_transform();
	glm::mat4 get_global_transform_inverse();
	glm::mat3 get_global_rotation_matrix() const;
	glm::vec3 get_world_position();
	glm::vec3 get_local_rotation();
	glm::mat3 getWorldRotation(); //TODO
	glm::vec3 get_local_rotation_degrees();

	glm::vec3 get_forward_vector();
	glm::vec3 getUpVector(); //TODO
	glm::vec3 get_right_vector(); 

	glm::vec3 get_scale();

	glm::quat get_quaternion_rotation() const;

	scene* get_scene() const;

	////////////
	void addChild(object_3d* child);
	object_3d* get_parent() const;
	std::vector<object_3d*>& get_children();
	object_3d* get_child_by_tag(std::string* tag);
	

	//UI
	void ui_get_scene_structure_recursively(ImGuiTreeNodeFlags flags);
	virtual void draw_object_specific_ui();

protected:
	virtual ~object_3d();
	scene* scene_;
	glm::mat4 transform_local_ = glm::mat4(1.0f); //local transform
	glm::mat4 transform_global_ = glm::mat4(1.0f); //global transform is recalculated for each frame //TODO: may optimize
	struct render_context* render_context_;
	global_context* global_context_;
	
	glm::vec3 forward_vector_local_ = glm::vec3(0, 0, 1);
	glm::vec3 upward_vector_local_ = glm::vec3(0, 1, 0);
	glm::vec3 right_vector_local_ = glm::vec3(1, 0, 0);

	virtual void on_destroy(); //called before object is deleted
	virtual int draw_self(); //implement drawing code here,its executed when traversing the scene tree every frame 
	virtual int draw_self_shadow_pass(); //called when running shadow pass
	virtual int draw_self_custom_pass(shader_program* shader_program); //called when running custom pass
	virtual void on_transform_changed(); //called whenever the objects transforms change

	//FLAGS
	bool IGNORE_IN_SCENE_TREE_VIEW = false;
};
