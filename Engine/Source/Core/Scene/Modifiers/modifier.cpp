#include "modifier.h"
#include "../object_3d.h"

modifier::modifier(object_3d* parent_game_object_3d)
{
	this->parent = parent_game_object_3d;
}

void modifier::draw_gui()
{
}

int modifier::get_id()
{
	return -1;
}

void modifier::on_parent_recalculate_transforms()
{
}

void modifier::on_parent_draw()
{
}

object_3d* modifier::get_parent() const
{
	return this->parent;
}
