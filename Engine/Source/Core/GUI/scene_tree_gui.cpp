#include "scene_tree_gui.h"


scene_tree_gui::scene_tree_gui(scene* scene)
{
	scene_ = scene;
}

void scene_tree_gui::gui_tick()
{
	//sceen tree
	ImGui::Begin("Scene Tree", &is_active, ImGuiWindowFlags_MenuBar);
	ImGuiTreeNodeFlags node_flags = ImGuiTreeNodeFlags_OpenOnArrow
							  | ImGuiTreeNodeFlags_SpanAvailWidth;
	scene_->get_root()->ui_get_scene_structure_recursively(node_flags);
	ImGui::End();
}
