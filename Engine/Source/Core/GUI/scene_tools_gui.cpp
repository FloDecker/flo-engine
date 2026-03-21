#include "scene_tools_gui.h"

#include "imgui.h"
#include "../Renderer/Shader/compute_shader.h"
#include "../Scene/scene.h"
#include "../Scene/SceneTools/SurfelManagerOctree.h"

void scene_tools_gui::gui_tick()
{
	ImGui::Begin("Debug tools", &is_active, ImGuiWindowFlags_MenuBar);
	if (ImGui::Button("Recalculate bounding boxes"))
	{
		scene_->recalculate_from_root();
	}


	
	if (scene_->get_surfel_manager() != nullptr)
	{
		scene_->get_surfel_manager()->draw_ui();

	}
	ImGui::End();
}
