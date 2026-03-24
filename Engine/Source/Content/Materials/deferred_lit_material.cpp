#include "deferred_lit_material.h"
#define GLM_ENABLE_EXPERIMENTAL
#include <format>
#include <gtx/string_cast.hpp>

deferred_lit_material::deferred_lit_material()
{
    shader_ = std::make_unique<shader_program>();
    shader_->loadFromFile(PATH_TO_LIT_SHADER);
    shader_->render_method = DEFERRED;
}

deferred_lit_material::~deferred_lit_material() = default;

void deferred_lit_material::set_color(const glm::ivec3 color)
{
    color_.single_value = int_255_to_float(color);
    color_.using_single_value = true;
    set_needs_to_be_recompiled();
}

void deferred_lit_material::set_color(texture* color)
{
    color_.texture = color;
    color_.using_single_value = false;
    set_needs_to_be_recompiled();
}

void deferred_lit_material::set_normal(const glm::ivec3 normal)
{
    normal_.single_value = int_255_to_float(normal);
    normal_.using_single_value = true;
    set_needs_to_be_recompiled();
}

void deferred_lit_material::set_normal(texture* normal)
{
    normal_.texture = normal;
    normal_.using_single_value = false;
    set_needs_to_be_recompiled();
}

void deferred_lit_material::set_emission(const glm::ivec3 emission)
{
    emission_.single_value = int_255_to_float(emission);
    emission_.using_single_value = true;
    set_needs_to_be_recompiled();
}

void deferred_lit_material::set_emission(texture* emission)
{
    emission_.texture = emission;
    emission_.using_single_value = false;
    set_needs_to_be_recompiled();
}

void deferred_lit_material::set_roughness(const int roughness)
{
    roughness_.single_value = int_255_to_float(roughness);
    roughness_.using_single_value = true;
    set_needs_to_be_recompiled();
}

void deferred_lit_material::set_roughness(texture* roughness)
{
    roughness_.texture = roughness;
    roughness_.using_single_value = false;
    set_needs_to_be_recompiled();
}

void deferred_lit_material::set_metallic(const int metallic)
{
    metallic_.single_value = int_255_to_float(metallic);
    metallic_.using_single_value = true;
    set_needs_to_be_recompiled();
}

void deferred_lit_material::set_metallic(texture* metallic)
{
    metallic_.texture = metallic;
    metallic_.using_single_value = false;
    set_needs_to_be_recompiled();
}

void deferred_lit_material::set_ao(int ao)
{
    ao_.single_value = int_255_to_float(ao);
    ao_.using_single_value = true;
    set_needs_to_be_recompiled();
}

void deferred_lit_material::set_ao(texture* ao)
{
    ao_.texture = ao;
    ao_.using_single_value = false;
    set_needs_to_be_recompiled();
}

void deferred_lit_material::set_uv_scale(glm::vec2 uv_scale)
{
    uv_scale_ = uv_scale;
    set_needs_to_be_recompiled();
}

void deferred_lit_material::set_uv_scale(float uv_scale)
{
    set_uv_scale({uv_scale,uv_scale});
}


void deferred_lit_material::create_shader_definition(const sampler_single_value_float_3* val,
                                                     std::string preprocessor_name) const
{
    if (val->using_single_value)
    {
        shader_->insert_preprocessor_definition(std::format("__ENGINE_{}_VALUE", preprocessor_name),
                                                create_glsl_definition(val->single_value));
    }
    else
    {
        shader_->insert_preprocessor_definition(std::format("__ENGINE_{}_TEXTURE", preprocessor_name), "");
    }
}

void deferred_lit_material::create_shader_definition(const sampler_single_value_float* val,
                                                     std::string preprocessor_name) const
{
    if (val->using_single_value)
    {
        shader_->insert_preprocessor_definition(std::format("__ENGINE_{}_VALUE", preprocessor_name),
                                                create_glsl_definition(val->single_value));
    }
    else
    {
        shader_->insert_preprocessor_definition(std::format("__ENGINE_{}_TEXTURE", preprocessor_name), "");
    }
}

void deferred_lit_material::add_texture_if_required(const sampler_single_value_float_3* val,
    std::string preprocessor_name) const
{
    if (!val->using_single_value)
    {
        shader_->addTexture(val->texture, std::format("_ENGINE_{}_TEXTURE_SAMPLER", preprocessor_name).c_str());
    }
}

void deferred_lit_material::add_texture_if_required(const sampler_single_value_float* val,
                                                    std::string preprocessor_name) const
{
    if (!val->using_single_value)
    {
        shader_->addTexture(val->texture, std::format("_ENGINE_{}_TEXTURE_SAMPLER", preprocessor_name).c_str());
    }
}


bool deferred_lit_material::build_material_pre_compilation() const
{
    create_shader_definition(&color_, "ALBEDO");
    create_shader_definition(&normal_, "NORMAL");
    create_shader_definition(&emission_, "EMISSIVE");
    create_shader_definition(&roughness_, "ROUGHNESS");
    create_shader_definition(&metallic_, "METALLIC");
    
    shader_->insert_preprocessor_definition("__ENGINE_UV_SCALE_VALUE", create_glsl_definition(uv_scale_));

    return true;
}

bool deferred_lit_material::build_material_post_compilation() const
{
    add_texture_if_required(&color_, "ALBEDO");
    add_texture_if_required(&normal_, "NORMAL");
    add_texture_if_required(&emission_, "EMISSIVE");
    add_texture_if_required(&roughness_, "ROUGHNESS");
    add_texture_if_required(&metallic_, "METALLIC");

    return true;
}
