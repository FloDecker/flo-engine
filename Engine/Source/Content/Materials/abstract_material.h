#pragma once
#include <memory>
#include "../../Core/Renderer/Shader/shader_program.h"
class abstract_material
{
public:
    
    virtual ~abstract_material() = default;
    
    abstract_material();

    [[nodiscard]] shader_program* shader()
    {
        if (needs_to_be_compiled_) return compile_shader();
        return shader_.get();
    }

    shader_program* compile_shader();

protected:
    std::unique_ptr<shader_program> shader_;
    static glm::vec3 int_255_to_float(glm::ivec3 int_255);
    static float int_255_to_float(int int_255);
    static std::string create_glsl_definition(glm::vec3 vec3);
    static std::string create_glsl_definition(glm::vec2 vec2);
    static std::string create_glsl_definition(float f);
    
    void set_needs_to_be_recompiled();
private:
    
    bool needs_to_be_compiled_ = true;
    virtual bool build_material_pre_compilation() const;
    virtual bool build_material_post_compilation() const;
};
