#include "abstract_render_pipeline.h"


void abstract_render_pipeline::render(camera* camera)
{
}

abstract_render_pipeline::~abstract_render_pipeline() 
= default;

abstract_render_pipeline::abstract_render_pipeline(scene* scene)
{
    scene_ = scene;
}

void abstract_render_pipeline::add_size_change_listener(eventpp::CallbackList<void(glm::ivec2)>* texture_change_dispatcher)
{
    texture_change_dispatcher->append([this](glm::ivec2 i)
    {
        resize_attach_textures(i.x, i.y);
    });
}

void abstract_render_pipeline::attach_scene(scene* scene)
{
    scene_ = scene;
}

void abstract_render_pipeline::resize_attach_textures(unsigned x, unsigned y)
{
}
