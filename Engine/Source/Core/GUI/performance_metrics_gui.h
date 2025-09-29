#pragma once
#include <map>

#include "gui_base.h"

class performance_metrics;
class scene;



class performance_metrics_gui : public gui_base
{
private:
	performance_metrics* performance_metrics_;
protected:
	void gui_tick() override;

public:
	performance_metrics_gui(performance_metrics* performance_metrics);
};
