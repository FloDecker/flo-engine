#pragma once

enum primitive_type
{
	primitive_undefined,
	primitive_mesh,
	primitive_sphere,
	primitive_plane,
	primitive_box,
	primitive_line
};

class primitive
{
	bool isLoaded = false;
	bool mesh_calculation_ran = false;
	void run_mesh_calculations();

public:
	virtual ~primitive() = default;
	virtual primitive_type get_primitive_type() { return primitive_undefined; }
	virtual int load() = 0;
	virtual int draw() = 0;

	template <typename T>
	T* as()
	{
		return (get_primitive_type() == T::Type) ? dynamic_cast<T*>(this) : nullptr;
	}
};
