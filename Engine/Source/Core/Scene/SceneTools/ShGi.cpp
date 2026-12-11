#include "ShGi.h"

#include "../../Renderer/Shader/compute_shader.h"


sh_gi::sh_gi(scene* scene)
{
    scene_ = scene;
    sh_ssbo_ = new ssbo<glm::vec4>();
    sh_ssbo_->init_buffer_object(BUFFER_SIZE, BINDING);
    sh_ssbo_->init_buffer_object(BUFFER_SIZE, BINDING);

    transform_texture_to_sh_ = std::make_unique<compute_shader>();
    transform_texture_to_sh_->loadFromFile("EngineContent/ComputeShader/CubeMapToSH.glsl");
    transform_texture_to_sh_->compile_shader();
}

void sh_gi::load_cube_map_into_buffer(texture_2d* texture, const unsigned int position) const
{
    transform_texture_to_sh_->addTexture(texture, "cubemap");
    transform_texture_to_sh_->setUniformInt("insert_pos", static_cast<int>(position));
}

void sh_gi::update_shaders() const
{
    transform_texture_to_sh_->recompile_if_changed();
    transform_texture_to_sh_->dispatch();
}
