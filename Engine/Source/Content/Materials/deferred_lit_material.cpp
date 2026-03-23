#include "deferred_lit_material.h"
#define GLM_ENABLE_EXPERIMENTAL
#include <gtx/string_cast.hpp>

deferred_lit_material::deferred_lit_material()
{
    shader_ = std::make_unique<shader_program>();
    shader_->loadFromFile(PATH_TO_LIT_SHADER);
    shader_->render_method = DEFERRED;
}

deferred_lit_material::~deferred_lit_material() = default;

void deferred_lit_material::set_color_value(const glm::ivec3 color)
{
    color_ = int_255_to_float(color);
    set_needs_to_be_recompiled();
}

void deferred_lit_material::set_normal_value(const glm::ivec3 normal)
{
    normal_ = int_255_to_float(normal);
    set_needs_to_be_recompiled();

}

void deferred_lit_material::set_emission_value(const glm::ivec3 emission)
{
    emission_ = int_255_to_float(emission);
    set_needs_to_be_recompiled();

}

void deferred_lit_material::set_roughness_value(const int roughness)
{
    roughness_ = int_255_to_float(roughness);
    set_needs_to_be_recompiled();

}

void deferred_lit_material::set_metallic_value(const int metallic)
{
    metallic_ = int_255_to_float(metallic);
    set_needs_to_be_recompiled();
}


bool deferred_lit_material::build_material() const
{
    shader_->insert_preprocessor_definition("__ENGINE_ALBEDO_VALUE", create_glsl_definition(color_));
    shader_->insert_preprocessor_definition("__ENGINE_NORMAL_VALUE", create_glsl_definition(normal_));
    shader_->insert_preprocessor_definition("__ENGINE_EMISSIVE_VALUE", create_glsl_definition(emission_));
    shader_->insert_preprocessor_definition("__ENGINE_ROUGHNESS_VALUE", create_glsl_definition(roughness_));
    shader_->insert_preprocessor_definition("__ENGINE_METALLIC_VALUE", create_glsl_definition(metallic_));
    return true;
}
