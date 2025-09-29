#pragma once
#include <vector>

#include "gui_base.h"

class gui_manager
{
public:
	void addGUI(gui_base* gui);
	void tickGUI() const;

private:
	std::vector<gui_base*> GUIs;
};
