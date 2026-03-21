#pragma once
#include "primitive.h"
#include "../../CommonDataStructures/struct_vertex_array.h"

class quad_fill_screen final: public primitive
{
public:
	int load() override;
	int draw() override;
	static bool loaded;
	static unsigned int VBO;
	static unsigned int VAO;
	~quad_fill_screen() override;

private:
	float quadVertices[24] = {
		// vertex attributes for a quad that fills the entire screen in Normalized Device Coordinates.
		// positions   // texCoords
		-1.0f, 1.0f, 0.0f, 1.0f,
		-1.0f, -1.0f, 0.0f, 0.0f,
		1.0f, -1.0f, 1.0f, 0.0f,

		-1.0f, 1.0f, 0.0f, 1.0f,
		1.0f, -1.0f, 1.0f, 0.0f,
		1.0f, 1.0f, 1.0f, 1.0f
	};
};
