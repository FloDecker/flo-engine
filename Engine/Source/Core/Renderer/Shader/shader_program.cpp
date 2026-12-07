//
// Created by flode on 28/02/2023.
//

#include "shader_program.h"

#include <fstream>
#include <gtc/type_ptr.hpp>

#include "shader_headers.h"
#include "../../Scene/object_3d.h"
#include "../render_context.h"
#include "../../Scene/scene.h"


class texture;
auto vertexShaderTag = "//[vertex]";
auto fragmentShaderTag = "//[fragment]";

void shader_program::createVertexShaderInstruction(std::string* str_pointer) const
{
	str_pointer->append(VERSION_430);
	str_pointer->append("\n");

	if (flag_include_default_header_)
	{
		str_pointer->append(VERTEX_SHADER_HEADER_BASE);
		str_pointer->append("\n");
	}
	str_pointer->append(this->vertexShader_);
	
	if (flag_include_default_header_)
	{
		str_pointer->append(VERTEX_SHADER_FOOTER_BASE);
		str_pointer->append("\n");
	}
	
}

void shader_program::createFragmentShaderInstruction(std::string* str_pointer) const
{
	str_pointer->append(VERSION_430);
	str_pointer->append("\n");

	
	if (flag_include_default_header_)
	{
		str_pointer->append(FRAGMENT_SHADER_HEADER_DEFINE_DEFAULT_VERTEX_SHADER);
		str_pointer->append("\n");
	}
	
	if (render_method == DEFERRED)
	{
		str_pointer->append(FRAGMENT_SHADER_HEADER_DEFERRED_PASS);
		str_pointer->append("\n");
	} else if (render_method == FORWARD)
	{
		str_pointer->append(FRAGMENT_SHADER_HEADER_FORWARD);
		str_pointer->append("\n");
	}



	
	if (flag_include_dynamic_directional_light_)
	{
		str_pointer->append(FRAGMENT_SHADER_HEADER_DIRECT_LIGHT);
		str_pointer->append("\n");
	}

	if (flag_include_dynamic_ambient_light_)
	{
		str_pointer->append(FRAGMENT_SHADER_HEADER_AMBIENT_LIGHT);
		str_pointer->append("\n");
	}
	
	//insert user defined preprocessor definitions
	for (auto const& [definition, val] : preprocessor_definitions())
	{
		str_pointer->append("#define");
		str_pointer->append(" ");
		str_pointer->append(definition);
		str_pointer->append(" ");
		str_pointer->append(val);
		str_pointer->append("\n");
	}

	//user programs 
	str_pointer->append(this->fragmentShader_);

	//add footer 
	if (render_method == DEFERRED)
	{
		str_pointer->append(FRAGMENT_SHADER_FOOTHER_DEFERRED_PASS);
		str_pointer->append("\n");
	} else if (render_method == FORWARD)
	{
		str_pointer->append(FRAGMENT_SHADER_FOOTER_FORWARD);
		str_pointer->append("\n");
	}
}

void shader_program::loadFromFile(std::string pathOfMaterial)
{
	material_path_ = pathOfMaterial;
	//read shader 
	std::ifstream materialFileStream;
	materialFileStream.open(pathOfMaterial);
	shaderType lastShaderTag = NONE;
	std::string vertexShader;
	std::string fragmentShader;

	if (!materialFileStream.is_open())
	{
		return;
	}

	struct stat result;
	if (stat(pathOfMaterial.c_str(), &result) == 0)
	{
		mod_time_ = result.st_mtime;
	}

	std::string line;
	while (materialFileStream.good())
	{
		std::getline(materialFileStream, line);
		if (line == vertexShaderTag)
		{
			lastShaderTag = VERTEX;
			continue;
		}
		if (line == fragmentShaderTag)
		{
			lastShaderTag = FRAGMENT;
			continue;
		}
		switch (lastShaderTag)
		{
		case NONE:
			break;
		case VERTEX:
			vertexShader.append(line);
			vertexShader.append("\n");
			break;
		case FRAGMENT:
			fragmentShader.append(line);
			fragmentShader.append("\n");

			break;
		}
	}

	materialFileStream.close();
	this->fragmentShader_ = fragmentShader;
	this->vertexShader_ = vertexShader;
}

void shader_program::setShader(char* fragmentShader, char* vertexShader)
{
	this->fragmentShader_ = fragmentShader;
	this->vertexShader_ = vertexShader;
}

int shader_program::compile_shader(bool recompile)
{
	if (compiled && !recompile) return 0;


	unsigned int vertexShader;
	vertexShader = glCreateShader(GL_VERTEX_SHADER);

	std::string vertexShaderComplete;
	this->createVertexShaderInstruction(&vertexShaderComplete);
	auto pVertex = static_cast<char*>(malloc(vertexShaderComplete.size() + 1));
	memcpy_s(pVertex, vertexShaderComplete.size() + 1, vertexShaderComplete.data(), vertexShaderComplete.size() + 1);
	glShaderSource(vertexShader, 1, &pVertex, nullptr);
	glCompileShader(vertexShader);

	int success;
	char infoLog[512];

	glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(vertexShader, 512, nullptr, infoLog);
		std::cout << "Failed to compile vertex shader Log: " << (material_path_.empty()? "" : "Source: " + material_path_) << "\n" << infoLog << std::endl;
	
		std::cout << "FAILED VERTEX SHADER:" << std::endl;
		std::cout << pVertex << std::endl;
		free(pVertex);

		if (compiled)
		{
			glDeleteProgram(this->shaderProgram_);
		}
		compiled = false;

		return -1;
	}

	free(pVertex);


	unsigned int fragmentShader;
	fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

	std::string fragmentShaderComplete;
	this->createFragmentShaderInstruction(&fragmentShaderComplete);
	auto pFragment = static_cast<char*>(malloc(fragmentShaderComplete.size() + 1));
	memcpy_s(pFragment, fragmentShaderComplete.size() + 1, fragmentShaderComplete.data(),
	         fragmentShaderComplete.size() + 1);
	glShaderSource(fragmentShader, 1, &pFragment, nullptr);
	glCompileShader(fragmentShader);


	glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(fragmentShader, 512, nullptr, infoLog);
		std::cout << "Failed to compile fragment shader Log: " << (material_path_.empty()? "" : "Source: " + material_path_) << "\n" << infoLog << std::endl;
		std::cout << "FAILED FRAGMENT SHADER:" << std::endl;
		std::cout << pFragment << std::endl;
		free(pFragment);

		if (compiled)
		{
			glDeleteProgram(this->shaderProgram_);
		}
		compiled = false;

		return -1;
	}
	free(pFragment);


	if (!compiled)
	{
		//compiling for the first time
		this->shaderProgram_ = glCreateProgram();
	}
	else
	{
		//recompiling
		glDetachShader(shaderProgram_, fragmentShaderID_);
		glDetachShader(shaderProgram_, vertexShaderID_);
	}

	fragmentShaderID_ = fragmentShader;
	vertexShaderID_ = vertexShader;

	glAttachShader(this->shaderProgram_, vertexShader);
	glAttachShader(this->shaderProgram_, fragmentShader);
	glLinkProgram(this->shaderProgram_);

	GLint isLinked = 0;
	glGetProgramiv(this->shaderProgram_, GL_LINK_STATUS, &isLinked);
	if (isLinked == GL_FALSE)
	{
		glGetProgramInfoLog(this->shaderProgram_, 512, nullptr, infoLog);
		std::cout << "Failed to link shader " << infoLog << std::endl;
	}

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);

	compiled = true;
	return 1;
}

void shader_program::add_header_uniforms(object_3d* object_3d, render_context* renderContext)
{
	if (flag_include_default_header_)
	{
		this->setUniformMatrix4("mMatrix", value_ptr(object_3d->get_global_transform()));
		this->setUniformMatrix4("vMatrix", value_ptr(*renderContext->camera->getView()));
		this->setUniformMatrix4("pMatrix", value_ptr(*renderContext->camera->getProjection()));
		this->set_uniform_vec3_f("cameraPosWS", value_ptr(*renderContext->camera->getWorldPosition()));
	}

	//if (flag_include_dynamic_directional_light_)
	//{
	//	this->set_uniform_float(name_direct_light_intensity, object_3d->get_scene()->get_scene_direct_light()->intensity);
	//}
	if (flag_include_dynamic_ambient_light_)
	{
		struct_color_range* color_range = object_3d->get_scene()->get_ao_color_at(0, glm::vec3(0, 0, 0));
		this->set_uniform_array_float(name_ambient_light_colors_sample_positions, &color_range->sample_points);
		this->set_uniform_array_vec3_f(name_u_ambient_light_colors, &color_range->colors);
	}
}

void shader_program::set_shader_header_include(shader_header_includes include, bool include_header)
{
	switch (include)
	{
	case DEFAULT_HEADERS:
		flag_include_default_header_ = include_header;
		break;
	case DYNAMIC_DIRECTIONAL_LIGHT:
		flag_include_dynamic_directional_light_ = include_header;
		break;
	case DYNAMIC_AMBIENT_LIGHT:
		flag_include_dynamic_ambient_light_ = include_header;
		break;
	case GAUSSIAN_LIGHTING:
		flag_gaussian_lighting_ = include_header;
		break;
	}
	if (compiled) compile_shader(true);
}
