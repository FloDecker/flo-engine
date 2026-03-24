#pragma once
#include <glm.hpp>
#include <vector>

struct vertex
{
	glm::vec3 position = {0,0,0};
	glm::vec3 normal = {0,0,1} ;
	glm::vec3 vertex_color = {0,0,0};
	glm::vec3 tangent = {0,1,0};
	glm::vec3 bitangent = {1,0,0};
	glm::vec2 tex_coords = {0,0};
};

struct struct_vertex_array
{
	std::vector<vertex>* vertices; //an array of vertices 
	std::vector<unsigned int>* indices; //indexes which of the vertices from the vertex array from a face
};
