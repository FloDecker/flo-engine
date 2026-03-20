#include "mesh_3d.h"
#include "../scene.h"
#include "../Modifiers/Implementations/Colliders/mesh_collider.h"

mesh_3d::mesh_3d(object_3d* parent, ::mesh* mesh) : object_3d(parent)
{
	this->mesh_ = mesh;
	for (int i = 0; i < this->mesh_->vertexArrays.size(); i++)
	{
		auto v = this->mesh_->vertexArrays[i];
		auto s = (this->mesh_->materials.size() > i) ? this->mesh_->materials[i] : nullptr;

		auto p = new primitive_instance(this, v, s);
		primitives_.push_back(p);
	}

	add_modifier(std::make_unique<mesh_collider>(this, mesh));
}

bool mesh_3d::set_material(shader_program* shader_program)
{
	return set_material_at(shader_program, 0);
}

bool mesh_3d::set_material_at(shader_program* material, unsigned int pos) const
{
	if (material == nullptr)
	{
		return false;
	}
	if (pos >= primitives_.size())
	{
		return false;
	}

	primitives_.at(pos)->set_shader(material);
	return true;
}

int mesh_3d::draw_self()
{
	for (auto p : primitives_)
	{
		p->draw(this->render_context_);
	}
	return 1;
}

int mesh_3d::draw_self_shadow_pass()
{
	for (auto p : primitives_)
	{
		p->draw_shadow_pass(this->render_context_);
	}
	return 1;
}

int mesh_3d::draw_self_custom_pass(shader_program* shader_program)
{
	for (auto p : primitives_)
	{
		p->draw_custom_pass(this->render_context_, shader_program);
	}
	return 1;
}
