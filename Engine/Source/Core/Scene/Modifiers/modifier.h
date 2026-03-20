#pragma once

class object_3d;

//a modifier is attached to an 3D object but doesn't have its own transform  
class modifier
{
public:
	virtual ~modifier() = default;
	modifier(object_3d* parent_game_object_3d);
	virtual void draw_gui();
	virtual int get_id() const = 0;
	virtual void on_parent_recalculate_transforms(); //called by owning object when its transforms are recalculated 
	virtual void on_parent_draw(); //called when parent object is drawn
	object_3d* get_parent() const;

protected:
	object_3d* parent;
};
