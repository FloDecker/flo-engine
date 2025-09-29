#pragma once
#include "gui_base.h"
#include "../Editor/global_context.h"

class log_gui : public gui_base
{
public:
	explicit log_gui(const global_context* global_context);

protected:
	void gui_tick() override;

private:
	logger* logger_;
};
