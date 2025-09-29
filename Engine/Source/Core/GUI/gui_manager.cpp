#include "gui_manager.h"

void gui_manager::addGUI(gui_base* gui)
{
	GUIs.push_back(gui);
}

void gui_manager::tickGUI() const
{
	for (gui_base* gui : GUIs)
	{
		gui->gui_tick();
	}
}
