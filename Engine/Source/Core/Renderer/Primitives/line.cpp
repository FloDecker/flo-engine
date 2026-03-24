#include "line.h"

#include <iostream>
#include <glm.hpp>
#include <GL/glew.h>

bool line::loaded = false;
unsigned int line::VBO = 0;
unsigned int line::VAO = 0;

line::line()
{
	line::load();
}

int line::load()
{
	if (loaded)
	{
		return 0;
	}
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);


	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);

	glBufferData(GL_ARRAY_BUFFER, sizeof(points_), points_, GL_STATIC_DRAW);
	generate_vertex_attributes_for_standard_vertices();
	
	loaded = true;
	return 1;
}

int line::draw()
{
	if (!loaded)
	{
		std::cerr << "Draw-call issued for vertex array that hasn't been loaded yet" << '\n';
		return -1;
	}
	glBindVertexArray(VAO);
	glDrawArrays(GL_LINES, 0, 2);
	glBindVertexArray(0);
	return 1;
}
