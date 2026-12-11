#pragma once
#include "sky_box.h"
#define SKY_SPHERE_PATH "EngineContent/Shader/SkySphere.glsl"

class sky_box_simple_sky_sphere final : public sky_box
{
public:
    explicit sky_box_simple_sky_sphere(object_3d* parent)
        : sky_box(parent)
    {
        sky_sphere_shader_->loadFromFile(SKY_SPHERE_PATH);
        sky_sphere_shader_->set_shader_header_include(DYNAMIC_AMBIENT_LIGHT, true);
        sky_sphere_shader_->compile_shader();
        recalculate_colors();
    }

    glm::vec3 color_ground = glm::vec3(0.2, 0.3, 0.4);
    glm::vec3 color_horizon = glm::vec3(0.5294, 0.8078, 0.9215);
    glm::vec3 color_zenith = glm::vec3(0.3882, 0.8980, 0.9490);

    float color_ground_range = 0.0;
    float color_horizon_range = 0.5;
    float color_zenith_range = 1.0;


    void draw_object_specific_ui() override;

protected:
    void recalculate_colors() override;
};
