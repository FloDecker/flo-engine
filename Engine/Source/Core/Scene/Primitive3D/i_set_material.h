#pragma once

class shader_program;

class i_set_material
{
public:
	virtual ~i_set_material() = default;
	virtual bool set_material(shader_program* shader_program) = 0;
};
