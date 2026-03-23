#pragma once
#include "abstract_material.h"
#define PATH_TO_LIT_SHADER "EngineContent/Shader/LitShader.glsl"

class deferred_lit_material : public abstract_material
{
public:
    deferred_lit_material();
    ~deferred_lit_material() override;

    void set_color_value(glm::ivec3 color);
    void set_normal_value(glm::ivec3 normal);
    void set_emission_value(glm::ivec3 emission);
    void set_roughness_value(int roughness);
    void set_metallic_value(int metallic);
    


private:
    glm::ivec3 color_ = {1, 1, 1};
    glm::ivec3 normal_ = {1, 1, 1};
    float roughness_ = 1;
    float metallic_ = 0;
    glm::ivec3 emission_ = {0, 0, 0};

    bool build_material() const override;

};
