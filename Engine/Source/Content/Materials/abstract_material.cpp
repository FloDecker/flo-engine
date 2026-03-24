#include "abstract_material.h"
#include <common.hpp>
#include <format>

abstract_material::abstract_material() = default;

shader_program* abstract_material::compile_shader()
{
    build_material_pre_compilation();
    shader_->compile_shader();
    build_material_post_compilation();
    needs_to_be_compiled_ = false;
    return shader_.get();
}

glm::vec3 abstract_material::int_255_to_float(const glm::ivec3 int_255)
{
    return {
        int_255_to_float(int_255.x),
        int_255_to_float(int_255.y),
        int_255_to_float(int_255.z)
    };
}

float abstract_material::int_255_to_float(const int int_255)
{
    return int_255 / 255.0f;
}

std::string abstract_material::create_glsl_definition(glm::vec3 vec3)
{
    return std::format("vec3({:.1f},{:.1f},{:.1f})", vec3.x, vec3.y, vec3.z);
}


std::string abstract_material::create_glsl_definition(glm::vec2 vec2)
{
    return std::format("vec2({:.1f},{:.1f})", vec2.x, vec2.y);
}

std::string abstract_material::create_glsl_definition(float f)
{
    return std::format("{:.1f}", f);
}


void abstract_material::set_needs_to_be_recompiled()
{
    needs_to_be_compiled_ = true;
}

bool abstract_material::build_material_pre_compilation() const
{
    printf("build_material_pre_compilation is not implemented!!");
    return false;
}

bool abstract_material::build_material_post_compilation() const
{
    printf("build_material_post_compilation is not implemented!!");
    return false;
}
