#pragma once
#include <glm.hpp>

struct struct_bounding_box
{
	glm::vec3 min = {0,0,0};
	glm::vec3 max = {0,0,0};
};

struct StructCenteredBoundingBox
{
	glm::vec3 center;
	glm::vec3 scale;
};


struct StructBoundingSphere
{
	glm::vec3 center;
	float radius;
};
