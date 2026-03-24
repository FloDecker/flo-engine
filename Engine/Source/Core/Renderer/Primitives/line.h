#pragma once
#include "primitive.h"

class line : public primitive
{
public:
	explicit line();
	int load() override;
	int draw() override;
	static bool loaded;
	static unsigned int VBO;
	static unsigned int VAO;

private:
	vertex points_[2] = {
		{
			.position = glm::vec3(0, 0, 0),
			.normal = glm::vec3(0, 0, 0),
			.tex_coords = glm::vec2(0, 0),
		},
		{
			.position = glm::vec3(0, 0, 1),
			.normal = glm::vec3(0, 0, 0),
			.tex_coords = glm::vec2(0, 0),
		}
	};
};
