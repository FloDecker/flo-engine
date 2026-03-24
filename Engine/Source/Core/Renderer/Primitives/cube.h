#pragma once
#include "primitive.h"


class cube : public primitive
{
public:
	explicit cube();
	static bool loaded;
	static unsigned int VBO;
	static unsigned int VAO;

	int load() override;
	int draw() override;

private:
	vertex points_[24] = {
		//bottom
		{
			.position = glm::vec3(-0.5, 0.5, -0.5),
			.normal = glm::vec3(0, 0, 0),
			.tex_coords = glm::vec2(0, 0),
		},
		{
			.position = glm::vec3(-0.5, 0.5, 0.5),
			.normal = glm::vec3(0, 0, 0),
			.tex_coords = glm::vec2(0, 0),
		},


		{
			.position = glm::vec3(-0.5, 0.5, 0.5),
			.normal = glm::vec3(0, 0, 0),
			.tex_coords = glm::vec2(0, 0),
		},
		{
			.position = glm::vec3(0.5, 0.5, 0.5),
			.normal = glm::vec3(0, 0, 0),
			.tex_coords = glm::vec2(0, 0),
		},


		{
			.position = glm::vec3(0.5, 0.5, 0.5),
			.normal = glm::vec3(0, 0, 0),
			.tex_coords = glm::vec2(0, 0),
		},
		{
			.position = glm::vec3(0.5, 0.5, -0.5),
			.normal = glm::vec3(0, 0, 0),
			.tex_coords = glm::vec2(0, 0),
		},


		{
			.position = glm::vec3(0.5, 0.5, -0.5),
			.normal = glm::vec3(0, 0, 0),
			.tex_coords = glm::vec2(0, 0),
		},
		{
		.position = 	glm::vec3(-0.5, 0.5, -0.5),
		.normal = 	glm::vec3(0, 0, 0),
		.tex_coords = 	glm::vec2(0, 0),
		}
		//middle
		,
		{
		.position = 	glm::vec3(0.5, 0.5, 0.5),
		.normal = 	glm::vec3(0, 0, 0),
		.tex_coords = 	glm::vec2(0, 0),
		},
		{
		.position = 	glm::vec3(0.5, -0.5, 0.5),
		.normal = 	glm::vec3(0, 0, 0),
		.tex_coords = 	glm::vec2(0, 0),
		},

		{
			.position = glm::vec3(-0.5, 0.5, 0.5),
			.normal = glm::vec3(0, 0, 0),
			.tex_coords = glm::vec2(0, 0),
		},
		{
			.position = glm::vec3(-0.5, -0.5, 0.5),
			.normal = glm::vec3(0, 0, 0),
			.tex_coords = glm::vec2(0, 0),
		},

		{
			.position = glm::vec3(0.5, 0.5, -0.5),
			.normal = glm::vec3(0, 0, 0),
			.tex_coords = glm::vec2(0, 0),
		},
		{
			.position = glm::vec3(0.5, -0.5, -0.5),
			.normal = glm::vec3(0, 0, 0),
			.tex_coords = glm::vec2(0, 0),
		},


		{
			.position = glm::vec3(-0.5, 0.5, -0.5),
			.normal = glm::vec3(0, 0, 0),
			.tex_coords = glm::vec2(0, 0),
		},
		{
			.position = glm::vec3(-0.5, -0.5, -0.5),
			.normal = glm::vec3(0, 0, 0),
			.tex_coords = glm::vec2(0, 0),
		},

		//top
		{
			.position = glm::vec3(-0.5, -0.5, -0.5),
			.normal = glm::vec3(0, 0, 0),
			.tex_coords = glm::vec2(0, 0),
		},
		{
			.position = glm::vec3(-0.5, -0.5, 0.5),
			.normal = glm::vec3(0, 0, 0),
			.tex_coords = glm::vec2(0, 0),
		},


		{
			.position = glm::vec3(-0.5, -0.5, 0.5),
			.normal = glm::vec3(0, 0, 0),
			.tex_coords = glm::vec2(0, 0),
		},
		{
			.position = glm::vec3(0.5, -0.5, 0.5),
			.normal = glm::vec3(0, 0, 0),
			.tex_coords = glm::vec2(0, 0),
		},


		{
			.position = glm::vec3(0.5, -0.5, 0.5),
			.normal = glm::vec3(0, 0, 0),
			.tex_coords = glm::vec2(0, 0),
		},
		{
			.position = glm::vec3(0.5, -0.5, -0.5),
			.normal = glm::vec3(0, 0, 0),
			.tex_coords = glm::vec2(0, 0),
		},


		{
			.position = glm::vec3(0.5, -0.5, -0.5),
			.normal = glm::vec3(0, 0, 0),
			.tex_coords = glm::vec2(0, 0),
		},
		{
			.position = glm::vec3(-0.5, -0.5, -0.5),
			.normal = glm::vec3(0, 0, 0),
			.tex_coords = glm::vec2(0, 0),
		}

	};
};
