#pragma once
#include "gui_base.h"
#include "../Scene/scene.h"


class scene_tree_gui : public gui_base
{
public:
	scene_tree_gui(scene* scene);

private:
	scene* scene_;

protected:
	void gui_tick() override;
};
