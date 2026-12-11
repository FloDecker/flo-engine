#pragma once

#include "../scene.h"
#include "../../Renderer/ssbo.h"

class sh_gi
{
public:
    sh_gi(scene * scene);
    static constexpr  int BUFFER_SIZE = 512;
    static constexpr  int BINDING = 10;
    void load_cube_map_into_buffer(texture_2d* texture, unsigned int position) const;
    
    //this should be replaced by a parent
    void update_shaders() const;
private:
    scene * scene_;
    ssbo<glm::vec4> * sh_ssbo_;
    std::unique_ptr<compute_shader> transform_texture_to_sh_;
};
