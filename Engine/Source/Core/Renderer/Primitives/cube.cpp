#include "cube.h"
#include <iostream>

bool cube::loaded = false;
unsigned int cube::VBO = 0;
unsigned int cube::VAO = 0;


cube::cube()
{
	cube::load();
}

int cube::load()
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

int cube::draw()
{
	if (!loaded)
	{
		std::cerr << "Draw-call issued for vertex array that hasn't been loaded yet" << '\n';
		return -1;
	}
	glBindVertexArray(VAO);
	glDrawArrays(GL_LINES, 0, 24);
	glBindVertexArray(0);
	return 1;
}
