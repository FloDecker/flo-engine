//
// Created by flode on 04/03/2023.
//

#ifndef ENGINE_CAMERA3D_H
#define ENGINE_CAMERA3D_H

#include "../Renderer/render_context.h"
#include "object_3d.h"

class camera_3d : public object_3d {

private:
    
    render_context *renderContext_;

public:
    explicit camera_3d(object_3d *parent, render_context *renderContext);
    void setRenderContext(render_context *renderContext);
    render_context *getRenderContext();
    void calculateView();
    camera *get_camera() const;
protected:
    int draw_self() override;
};


#endif //ENGINE_CAMERA3D_H
