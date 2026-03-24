#pragma once
#include "../../CommonDataStructures/struct_vertex_array.h"
#include <GL/glew.h>

enum primitive_type
{
	primitive_undefined,
	primitive_mesh,
	primitive_sphere,
	primitive_plane,
	primitive_box,
	primitive_line
};

class primitive
{
	bool isLoaded = false;
	bool mesh_calculation_ran = false;
	void run_mesh_calculations();

public:
	virtual ~primitive() = default;
	virtual primitive_type get_primitive_type() { return primitive_undefined; }
	virtual int load() = 0;
	virtual int draw() = 0;

	template <typename T>
	T* as()
	{
		return (get_primitive_type() == T::Type) ? dynamic_cast<T*>(this) : nullptr;
	}
	
protected:
	static void generate_vertex_attributes_for_standard_vertices();
};

inline void primitive::generate_vertex_attributes_for_standard_vertices()
{
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(vertex), static_cast<void*>(nullptr));		//position - vec 3
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(vertex), (void*)sizeof(glm::vec3));			//normal   - vec 3
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(vertex), (void*)(sizeof(glm::vec3) * 2));	//vertex_color   - vec 3
	glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(vertex), (void*)(sizeof(glm::vec3) * 3));	//tangent   - vec 3
	glVertexAttribPointer(4, 3, GL_FLOAT, GL_FALSE, sizeof(vertex), (void*)(sizeof(glm::vec3) * 4));	//bitangent   - vec 3
	glVertexAttribPointer(5, 2, GL_FLOAT, GL_FALSE, sizeof(vertex), (void*)(sizeof(glm::vec3) * 5));	//uv       - vec 2
	glEnableVertexAttribArray(0);
	glEnableVertexAttribArray(1);
	glEnableVertexAttribArray(2);
	glEnableVertexAttribArray(3);
	glEnableVertexAttribArray(4);
	glEnableVertexAttribArray(5);
}
