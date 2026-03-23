#pragma once
#include "abstract_shader_program.h"

class compute_shader: public abstract_shader_program
{
public:
	void loadFromFile(std::string pathOfMaterial) override;
	int compile_shader(bool recompile = false) override;
private:
	std::string compute_shader_source_;
	unsigned int compute_shader_id;
};
