#include "sky_box.h"

struct_color_range* sky_box::get_sky_box_ao_color_range() const
{
	return sky_box_ao_color_range_;
}

void sky_box::recalculate_colors()
{
}

int sky_box::draw_self()
{
	sky_sphere_shader_->use();
	sky_sphere_shader_->add_header_uniforms(this, this->render_context_);
	glCullFace(GL_BACK);
	sky_sphere_->draw();
	glCullFace(GL_FRONT);
	return 1;
}