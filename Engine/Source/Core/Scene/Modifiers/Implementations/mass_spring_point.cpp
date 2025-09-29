#include "mass_spring_point.h"
#include "../../../PhysicsEngine/physics_engine.h"

#include "imgui.h"

mass_spring_point::mass_spring_point(object_3d* parent_game_object_3d):
	physics_object_modifier(parent_game_object_3d)
{
	physics_engine_->register_mass_spring_object(this);
}

void mass_spring_point::calculate_forces()
{
	add_force(-get_velocity() * damp);
}

void mass_spring_point::draw_gui()
{
	physics_object_modifier::draw_gui();
	ImGui::InputFloat("Damp", &this->damp);
}
