#pragma once

#include "abstract_render_pipeline.h"
#include "../primitives/quad_fill_screen.h"
#include "../framebuffer_object.h"
#include "../Shader/shader_program.h"


class default_deferred_render_pipeline final : public abstract_render_pipeline
{
public:
    default_deferred_render_pipeline(scene* scene);
    void render(camera* camera) override;
    ~default_deferred_render_pipeline() override;

protected:
    void resize_attach_textures(unsigned x, unsigned y) override;

private:
    quad_fill_screen* quad_screen_;
    framebuffer_object light_pass_buffer_;
    framebuffer_object g_buffer_;
    
    
    shader_program* light_pass_shader_;
    shader_program* post_processing_pass_shader_;
};
