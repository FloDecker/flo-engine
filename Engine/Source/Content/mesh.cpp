#include "mesh.h"

void mesh::initializeVertexArrays() const
{
	for (auto element : vertexArrays)
	{
		element->load();
	}
}
