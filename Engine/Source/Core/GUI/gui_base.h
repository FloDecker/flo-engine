#pragma once
#include <string>

class gui_base
{
	friend class gui_manager;

protected:
	bool is_active = true;

	virtual void gui_tick()
	{
	};
};
