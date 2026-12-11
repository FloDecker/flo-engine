#pragma once
#include "sky_box.h"

static const std::string material_path_ = "EngineContent/Shader/SkySphereAtmosphericScattering.glsl";

class sky_box_atmospheric_scattering : public sky_box
{
public:
    explicit sky_box_atmospheric_scattering(object_3d* parent)
        : sky_box(parent)
    {
        sky_sphere_shader_->loadFromFile(material_path_);
        sky_sphere_shader_->set_shader_header_include(DYNAMIC_DIRECTIONAL_LIGHT, true);
        sky_sphere_shader_->set_shader_header_include(DYNAMIC_AMBIENT_LIGHT, true);
        sky_sphere_shader_->compile_shader();
    }
};
