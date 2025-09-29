#pragma once

struct render_context;
class primitive;
class shader_program;
class object_3d;

class primitive_instance
{
public:
	primitive_instance(object_3d* parent, primitive* primitive);
	primitive_instance(object_3d* parent, primitive* primitive, shader_program* shaderProgram);
	primitive* primitive;

	void draw(render_context* render_context) const;
	void draw_shadow_pass(render_context* render_context) const;
	void draw_custom_pass(render_context* render_context, shader_program* shader_program) const;

	bool has_shader() const;
	void set_shader(shader_program* shader_program);

private:
	shader_program* shaderProgram_;
	object_3d* parent_;
};
