#pragma once
#include "../object_3d.h"
#include "../../Renderer/Primitives/line.h"

class line_3d : public object_3d
{
public:
	explicit line_3d(object_3d* parent, glm::vec3 pos_0, glm::vec3 pos_1);
	int draw_self() override;
	glm::vec3 pos_0;
	glm::vec3 pos_1;
	glm::vec3 color = {1, 0, 0};
	void set_positions(glm::vec3 pos_0, glm::vec3 pos_1);
};
