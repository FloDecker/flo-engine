#pragma once
#include "gui_base.h"
#include "../Scene/scene.h"


class object_info_gui : public gui_base
{
public:
	object_info_gui(scene* scene);

private:
	scene* scene_;

protected:
	void gui_tick() override;
};
