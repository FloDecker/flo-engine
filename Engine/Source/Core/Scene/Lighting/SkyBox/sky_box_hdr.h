#pragma once
#include "sky_box.h"

#define SKY_SPHERE_PATH "EngineContent/Shader/SkySphereHDR.glsl"

class sky_box_hdr final: public sky_box
{
public:
    explicit sky_box_hdr(object_3d* parent, texture* hdr_texture)
        : sky_box(parent)
    {
        sky_sphere_shader_->loadFromFile(SKY_SPHERE_PATH);
        sky_sphere_shader_->compile_shader();
        sky_sphere_shader_->addTexture(hdr_texture,"hdr_texture");
    }
};
