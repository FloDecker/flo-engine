#include "a_single_primitive.h"

bool a_single_primitive::set_material(shader_program* shader_program)
{
	primitive_->set_shader(shader_program);
	return true;
}

int a_single_primitive::draw_self()
{
	primitive_->draw(this->render_context_);
	return 1;
}

int a_single_primitive::draw_self_shadow_pass()
{
	primitive_->draw_shadow_pass(this->render_context_);
	return 1;
}

int a_single_primitive::draw_self_custom_pass(shader_program* shader_program)
{
	primitive_->draw_custom_pass(this->render_context_, shader_program);
	return 1;
}

a_single_primitive::~a_single_primitive()
{
}
