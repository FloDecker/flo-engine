#pragma once
#include "../object_3d.h"
#include "../../Renderer/Primitives/cube.h"

class cube_3d: public object_3d
{
public:
    explicit cube_3d(object_3d *parent);
    int draw_self() override;
    glm::vec3 color = {1,0,0};
private:
    cube *cube_; 

};
