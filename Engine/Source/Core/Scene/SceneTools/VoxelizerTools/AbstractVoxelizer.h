#pragma once
#include "../../object_3d.h"
#include "../../scene.h"

class AbstractVoxelizer : public object_3d
{
public:
	explicit AbstractVoxelizer(object_3d* parent);

	int voxel_precision; //how many segments are put into a 1x1 units square
	virtual void recalculate() { std::wcout << "recalculate not implemented\n"; } //recalculate the voxel field
	virtual void load_into_voxel_texture(texture_3d* texture_3d)
	{
		std::wcout << "load_into_voxel_texture not implemented\n";
	} //load voxel data into 3d texture

	struct_bounding_box* get_as_bounding_box();
	//for debug
	bool show_voxels = true; //TODO:not implemented
};
