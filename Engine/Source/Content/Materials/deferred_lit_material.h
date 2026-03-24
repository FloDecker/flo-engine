#pragma once
#include <vec2.hpp>

#include "abstract_material.h"

#define PATH_TO_LIT_SHADER "EngineContent/Shader/LitShader.glsl"

class texture;

struct sampler_single_value_float_3
{
    glm::vec3 single_value;
    bool using_single_value = true;
    texture* texture = nullptr;
};

struct sampler_single_value_float
{
    float single_value;
    bool using_single_value = true;
    texture* texture = nullptr;
};

class deferred_lit_material : public abstract_material
{
public:
    deferred_lit_material();
    ~deferred_lit_material() override;

    void set_color(glm::ivec3 color);
    void set_color(texture* color);
    
    void set_normal(glm::ivec3 normal);
    void set_normal(texture* normal);
    
    void set_emission(glm::ivec3 emission);
    void set_emission(texture* emission);
    
    void set_roughness(int roughness);
    void set_roughness(texture* roughness);
    
    void set_metallic(int metallic);
    void set_metallic(texture* metallic);
    
    void set_ao(int ao);
    void set_ao(texture* ao);
    
    
    
    void set_uv_scale(glm::vec2 uv_scale);
    void set_uv_scale(float uv_scale);


private:
    sampler_single_value_float_3 color_ = sampler_single_value_float_3{.single_value = {1, 1, 1}};
    sampler_single_value_float_3 normal_ = sampler_single_value_float_3{.single_value = {0, 0, 1}};
    sampler_single_value_float_3 emission_ = sampler_single_value_float_3{.single_value = {0, 0, 0}};

    
    sampler_single_value_float roughness_ = sampler_single_value_float{.single_value = 1};
    sampler_single_value_float ao_ = sampler_single_value_float{.single_value = 1};
    sampler_single_value_float metallic_ = sampler_single_value_float{.single_value = 0};
    
    glm::vec2 uv_scale_ = glm::vec2{1.f, 1.f};
    
    void create_shader_definition(const sampler_single_value_float_3* val, std::string preprocessor_name) const;
    void create_shader_definition(const sampler_single_value_float* val, std::string preprocessor_name) const;
    
    void add_texture_if_required(const sampler_single_value_float_3* val, std::string preprocessor_name) const;
    void add_texture_if_required(const sampler_single_value_float* val, std::string preprocessor_name) const;

    bool build_material_pre_compilation() const override;
    bool build_material_post_compilation() const override;
};
