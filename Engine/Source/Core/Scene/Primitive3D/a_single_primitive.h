#pragma once
#include "i_set_material.h"
#include "../object_3d.h"
#include "../../Renderer/primitive_instance.h"

//This is the scene association of a single primitive object

class a_single_primitive : public object_3d, public i_set_material
{
public:
	bool set_material(shader_program* shader_program) override;

	explicit a_single_primitive(object_3d* parent, primitive_instance* primitive): object_3d(parent)
	{
		primitive_ = primitive;
	}

protected:
	int draw_self() override;
	int draw_self_shadow_pass() override;
	int draw_self_custom_pass(shader_program* shader_program) override;

private:
	primitive_instance* primitive_;
};
