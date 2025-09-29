#pragma once
#include "../object_3d.h"
#include "../../Renderer/Primitives/Cube.h"

class Cube3D: public object_3d
{
public:
    explicit Cube3D(object_3d *parent);
    int drawSelf() override;
    glm::vec3 color = {1,0,0};
private:
    Cube *cube_; 

};
