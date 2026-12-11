#pragma once
#include <string>
#include <iostream>

#include "texture.h"

enum texture_type
{
	IMAGE_TEXTURE,
	IMAGE_TEXTURE_HDR,
	FRAME_BUFFER_COLOR,
	FRAME_BUFFER_DEPTH,
};

class texture_2d : public texture
{
	std::string _path;
	void initialize_from_data(const unsigned char* data);
	void initialize_from_data(const float* data);
	
	bool are_texture_values_valid() const;

	//dimensions
	int width_ = 0;
	int height_ = 0;
	int channel_amount_ = 0;
	
	texture_type texture_type_;

	unsigned int internalformat_;
	unsigned int format_;
	unsigned int type_;
	unsigned int filtering_;

public:
	void initialize_as_depth_map_render_target(unsigned int width, unsigned int height);
	void initialize_as_frame_buffer(unsigned int width, unsigned int height, unsigned int internalformat, unsigned int format, unsigned int type, unsigned
	                                int texture_filtering);
	unsigned int get_texture() const;
	texture_2d* load_from_disk(const std::string& path);
	void resize(unsigned int width, unsigned int height);
	void generate_mip_map() const;
	void bind() const;

	void get_pixel_value(unsigned int x, unsigned int y, void* pixel_out) const;
	[[nodiscard]] int width() const
	{
		return width_;
	}

	[[nodiscard]] int height() const
	{
		return height_;
	}
};
