#pragma once
#include "gui_base.h"

class scene;

class scene_tools_gui : public gui_base
{
public:
	explicit scene_tools_gui(scene* scene)
		: scene_(scene)
	{
	}

protected:
	void gui_tick() override;

private:
	scene* scene_;
};
