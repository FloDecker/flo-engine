#ifndef ENGINE_SHADERPROGRAM_H
#define ENGINE_SHADERPROGRAM_H

#include "abstract_shader_program.h"


enum shader_header_includes
{
	DEFAULT_HEADERS,
	DYNAMIC_DIRECTIONAL_LIGHT,
	DYNAMIC_AMBIENT_LIGHT,
	GAUSSIAN_LIGHTING,
};

enum e_render_method
{
	FORWARD,
	DEFERRED,
	NONE
};

class shader_program: public abstract_shader_program
{
	std::string vertexShader_;
	std::string fragmentShader_;

	unsigned int vertexShaderID_;
	unsigned int fragmentShaderID_;
	
	void createVertexShaderInstruction(std::string* strPointer) const;
	void createFragmentShaderInstruction(std::string* strPointer) const;


	
	//todo: may rework this
	//flags
	bool flag_include_default_header_ = true;
	bool flag_include_dynamic_directional_light_ = false;
	bool flag_include_dynamic_ambient_light_ = false;
	bool flag_gaussian_lighting_ = false;

public:
	enum shaderType { NONE, FRAGMENT, VERTEX };
	e_render_method render_method = DEFERRED;

	void loadFromFile(std::string pathOfMaterial) override;
	int compile_shader(bool recompile = false) override;

	void setShader(char* fragmentShader, char* vertexShader);

	void add_header_uniforms(object_3d* object_3d, render_context* renderContext);


	void set_shader_header_include(shader_header_includes include, bool include_header);


	bool receives_dynamic_directional_light() const
	{
		return flag_include_dynamic_directional_light_;
	};


};

#endif //ENGINE_SHADERPROGRAM_H
