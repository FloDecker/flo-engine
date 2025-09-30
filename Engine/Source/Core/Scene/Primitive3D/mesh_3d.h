#pragma once
#include "../object_3d.h"
#include "../../Renderer/Primitives/vertex_array.h"
#include "../../Content/mesh.h"
#include "../../Renderer/Shader/shader_program.h"
#include <gtc/type_ptr.hpp>

#include "i_set_material.h"
#include "../../Renderer/primitive_instance.h"

//represents a 3D mesh

class mesh_3d : public object_3d, public i_set_material
{
	mesh* mesh_;
	std::vector<primitive_instance*> primitives_;

protected:
	int draw_self() override;
	int draw_self_shadow_pass() override;
	int draw_self_custom_pass(shader_program* shader_program) override;

public:
	explicit mesh_3d(object_3d* parent, mesh* mesh);
	bool set_material(shader_program* shader_program) override;
	bool set_material_at(shader_program* material, unsigned int pos) const;
};
