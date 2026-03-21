//
// Created by flode on 04/03/2023.
//

#ifndef ENGINE_CAMERA3D_H
#define ENGINE_CAMERA3D_H

#include "../Renderer/camera.h"
#include "object_3d.h"

class camera_3d final: public object_3d {

private:
    
    camera *camera_;

public:
    explicit camera_3d(object_3d *parent, camera *camera);
    camera *get_camera() const;
    void calculateView();
protected:
    int draw_self() override;
};


#endif //ENGINE_CAMERA3D_H
