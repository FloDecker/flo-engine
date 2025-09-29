#pragma once
#include <detail/type_quat.hpp>
#include "glm.hpp"

struct struct_bounding_box;
class line_3d;
class cube_3d;
class object_3d;
class scene;

struct debug_line_data
{
	glm::vec3 start;
	glm::vec3 end;
	glm::vec3 color;
	float ttl;
};

struct debug_cube_data
{
	glm::vec3 pos = {0,0,0};
	glm::quat rot = glm::quat();
	glm::vec3 scale = {1,1,1};
	
	glm::vec3 color = {1,1,1};
	
	float ttl;
};


class visual_debug_tools
{
public:
	explicit visual_debug_tools(scene* scene);
	void draw_debug_line(glm::vec3 pos_start, glm::vec3 pos_end, glm::vec3 color, float time = 0);
	void draw_debug_point(glm::vec3 position, float time = 0, glm::vec3 color = {1,1,1}, float size = 0.05);
	void draw_debug_cube(glm::vec3 position, float time = 0, glm::quat rot = glm::quat(), glm::vec3 scale = {1,1,1}, glm::vec3 color = {1,1,1});
	void draw_debug_cube(struct_bounding_box *bb,float time = 0, glm::vec3 color = {1,1,1});
	void draw_debug_tools(float delta);

private:
	scene* scene_;
	object_3d* debug_objects_root_;
	std::vector<debug_line_data> debug_lines_ ;
	std::vector<debug_cube_data> debug_cubes_ ;
	line_3d *line_3d_;
	cube_3d *cube_3d_;
};
