#pragma once
#include <vec2.hpp>
#include "../../External/eventpp/include/eventpp/callbacklist.h"

class camera;
class scene;

class abstract_render_pipeline
{
public:
    //renders given scene from the view of camera
    virtual void render(camera* camera);
    virtual ~abstract_render_pipeline();
    explicit abstract_render_pipeline(scene* scene);

    void add_size_change_listener(eventpp::CallbackList<void (glm::ivec2)>* texture_change_dispatcher);
    void attach_scene(scene* scene);

protected:
    scene* scene_;
    const glm::ivec2 default_render_target_dimensions_ = glm::ivec2(640, 480);
    virtual void resize_attach_textures(unsigned x, unsigned y);
};
