#include "object_info_gui.h"

object_info_gui::object_info_gui(scene* scene)
{
	scene_ = scene;
}

void object_info_gui::gui_tick()
{
	std::string name = "Name: ";
	float pos[3] = {0, 0, 0};
	float rot[3] = {0, 0, 0};
	float scale[3] = {0, 0, 0};
	bool disabled;
	if (scene_->has_selected_object())
	{
		disabled = false;

		name += scene_->get_selected_object()->name;
		pos[0] = scene_->get_selected_object()->get_world_position().x;
		pos[1] = scene_->get_selected_object()->get_world_position().y;
		pos[2] = scene_->get_selected_object()->get_world_position().z;

		rot[0] = scene_->get_selected_object()->get_local_rotation_degrees().x;
		rot[1] = scene_->get_selected_object()->get_local_rotation_degrees().y;
		rot[2] = scene_->get_selected_object()->get_local_rotation_degrees().z;

		scale[0] = scene_->get_selected_object()->get_scale().x;
		scale[1] = scene_->get_selected_object()->get_scale().y;
		scale[2] = scene_->get_selected_object()->get_scale().z;
	}
	else
	{
		name += "None selected";
		disabled = true;
	}

	ImGui::Begin("Object info", &is_active, ImGuiWindowFlags_MenuBar);
	ImGui::Text(name.c_str());
	ImGui::SeparatorText("Transform");
	ImGui::BeginDisabled(disabled);


	bool transform_changed = ImGui::DragFloat3("WS Position", pos,1,0,0 ,"%.3f", ImGuiInputTextFlags_CharsDecimal);
	transform_changed |= ImGui::DragFloat3("Rotation", rot,1,0,0 , "%.3f", ImGuiInputTextFlags_CharsDecimal);
	transform_changed |= ImGui::DragFloat3("Scale", scale, 1,0,0, "%.3f", ImGuiInputTextFlags_CharsDecimal);


	if (scene_->has_selected_object())
	{
		//draw object info info
		scene_->get_selected_object()->draw_object_specific_ui();
		//draw modifier info
		scene_->get_selected_object()->draw_modifier_ui();
	}

	ImGui::EndDisabled();
	ImGui::End();

	if (scene_->has_selected_object() && transform_changed)
	{
		scene_->get_selected_object()->set_position_global(pos[0], pos[1], pos[2]);
		scene_->get_selected_object()->set_rotation_local_degrees(rot[0], rot[1], rot[2]);
		scene_->get_selected_object()->set_scale(scale[0], scale[1], scale[2]);
	}
}
