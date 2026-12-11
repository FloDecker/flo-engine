#pragma once
#include <vec3.hpp>

#include "../../object_3d.h"
#include "../../scene.h"
#include "../../../Renderer/Primitives/uv_sphere.h"


class sky_box : public object_3d
{

public:
	explicit sky_box(object_3d* parent):object_3d(parent)
	{
		parent->get_scene()->register_sky_box(this);
		sky_box_ao_color_range_ = new struct_color_range{
			.sample_amount = 3,
			.colors = std::vector<glm::vec3>(3),
			.sample_points = std::vector<float>(3)
		};
		name = "simple_sky_box";
		set_scale(512);
		sky_sphere_ = new uv_sphere(32, 16);
		sky_sphere_shader_ = new shader_program();
	}

	struct_color_range* get_sky_box_ao_color_range() const;

protected:
	
	//function called by scene when sky parameters change
	virtual void recalculate_colors();
	int draw_self() override;
	struct_color_range* sky_box_ao_color_range_;
	
	uv_sphere* sky_sphere_;
	shader_program* sky_sphere_shader_;
};
