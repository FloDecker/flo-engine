#include "PointLight.h"

PointLight::PointLight(object_3d* parent): light(parent)
{
	add_tag("ENGINE_LIGHT_POINT");
}
