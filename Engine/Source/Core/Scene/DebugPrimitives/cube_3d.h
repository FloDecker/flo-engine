#pragma once
#include "../object_3d.h"
#include "../../Renderer/Primitives/Cube.h"

class cube_3d: public object_3d
{
public:
    explicit cube_3d(object_3d *parent);
    int drawSelf() override;
    glm::vec3 color = {1,0,0};
private:
    Cube *cube_; 

};
