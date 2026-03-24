#pragma once
#include "primitive.h"
#include <vector>


class vertex_array : public primitive
{
	struct_vertex_array vertex_array_;
	unsigned int VBO = 0;
	unsigned int VAO = 0;
	unsigned int EBO = 0;

	bool loaded = false;
	GLenum mode_ = GL_FILL;

public:
	vertex_array(std::vector<vertex>* vertices, std::vector<unsigned int>* indices);
	int load() override;
	int draw() override;


	bool set_draw_mode(GLenum mode);
	struct_vertex_array* get_vertex_array();
	primitive_type get_primitive_type() override;
};
