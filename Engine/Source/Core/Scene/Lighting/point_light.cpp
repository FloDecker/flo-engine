#include "point_light.h"

point_light::point_light(object_3d* parent): light(parent)
{
	add_tag("ENGINE_LIGHT_POINT");
}
