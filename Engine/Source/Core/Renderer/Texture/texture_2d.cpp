#include "texture_2d.h"

#include <format>
#include <GL/glew.h>
#include <stb_image.h>

#include "../../Editor/global_context.h"

void texture_2d::initialize_from_data(const unsigned char* data)
{
	if (!are_texture_values_valid()) return;
	
	glGenTextures(1, &texture_);
	glBindTexture(GL_TEXTURE_2D, texture_);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);


	glTexImage2D(GL_TEXTURE_2D, 0,GL_RGBA8, width_, height_, 0, (channel_amount_ == 3) ? GL_RGB : GL_RGBA,
	             GL_UNSIGNED_BYTE, data);
	glGenerateMipmap(GL_TEXTURE_2D);
	texture_type_ = IMAGE_TEXTURE;
	initialized_ = true;
}

void texture_2d::initialize_from_data(const float* data)
{
	if (!are_texture_values_valid()) return;
	
	glGenTextures(1, &texture_);
	glBindTexture(GL_TEXTURE_2D, texture_);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);


	glTexImage2D(GL_TEXTURE_2D, 0,GL_RGBA8, width_, height_, 0, (channel_amount_ == 3) ? GL_RGB : GL_RGBA,
	             GL_FLOAT, data);
	glGenerateMipmap(GL_TEXTURE_2D);
	texture_type_ = IMAGE_TEXTURE_HDR;
	initialized_ = true;
}

bool texture_2d::are_texture_values_valid() const
{
	if (initialized_)
	{
		std::cerr << "Texture2D already initialized\n";
		return false;
	}
	if (width_ == 0 || height_ == 0)
	{
		std::cerr << "Texture2D width or height cannot be zero\n";
		return false;
	}
	if (channel_amount_ < 3 || channel_amount_ > 4)
	{
		std::cerr << "texture needs 3 (RGB) or 4 (RGBA) channels \n";
		return false;
	}
	return true;
}

void texture_2d::initialize_as_depth_map_render_target(const unsigned int width, const unsigned int height)
{
	if (initialized_)
	{
		std::cerr << "Texture2D already initialized\n";
	}
	width_ = width;
	height_ = height;

	internalformat_ = GL_DEPTH_COMPONENT32;
	format_ = GL_DEPTH_COMPONENT;
	type_ = GL_FLOAT;
	
	glGenTextures(1, &texture_);
	glBindTexture(GL_TEXTURE_2D, texture_);
	glTexImage2D(GL_TEXTURE_2D, 0, internalformat_,
	             width_, height_, 0, format_, type_, nullptr);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	texture_type_ = FRAME_BUFFER_DEPTH;
	initialized_ = true;
}

void texture_2d::initialize_as_frame_buffer(unsigned int width, unsigned int height, unsigned int internalformat, unsigned int format, unsigned int type, unsigned
                                            int texture_filtering)
{
	if (initialized_)
	{
		std::cerr << "Texture2D already initialized\n";
	}
	width_ = width;
	height_ = height;
	internalformat_ = internalformat;
	format_ = format;
	type_ = type;
	filtering_ = texture_filtering;

	glGenTextures(1, &texture_);
	glBindTexture(GL_TEXTURE_2D, texture_);

	glTexImage2D(GL_TEXTURE_2D, 0, internalformat, width_, height_, 0, format, type, nullptr);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filtering_);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filtering_);
	texture_type_ = FRAME_BUFFER_COLOR;

	initialized_ = true;
}


unsigned texture_2d::get_texture() const
{
	return texture_;
}

texture_2d* texture_2d::load_from_disk(const std::string& path)
{
	_path = path;
	if (_path.ends_with(".hdr"))
	{
		std::printf("image %s loaded as an HDR image", _path.c_str());
		float* data = stbi_loadf(_path.c_str(), &width_, &height_, &channel_amount_, 0);
		if (!data)
		{
			std::cerr << "couldn't load image " << _path << '\n';
		}
		this->initialize_from_data(data);
		stbi_image_free(data);
	}
	else
	{
		unsigned char* data = stbi_load(_path.c_str(), &width_, &height_, &channel_amount_, 0);
		if (!data)
		{
			std::cerr << "couldn't load image " << _path << std::endl;
		}
		this->initialize_from_data(data);
		stbi_image_free(data);
	}
	return this;
}

void texture_2d::resize(unsigned int width, unsigned int height)
{
	switch (texture_type_)
	{
	case FRAME_BUFFER_DEPTH:
		width_ = width;
		height_ = height;
		glBindTexture(GL_TEXTURE_2D, texture_);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT,
		             width_, height_, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
		break;
	case FRAME_BUFFER_COLOR:
		width_ = width;
		height_ = height;
		glBindTexture(GL_TEXTURE_2D, texture_);
		glTexImage2D(GL_TEXTURE_2D, 0, internalformat_, width_, height_, 0, format_, type_, nullptr);
		break;
	case IMAGE_TEXTURE:
		std::cerr << "Can't resize texture\n";
	}
}

void texture_2d::generate_mip_map() const
{
	glBindTexture(GL_TEXTURE_2D, texture_);
	glGenerateMipmap(GL_TEXTURE_2D);
}

void texture_2d::bind() const
{
	glBindTexture(GL_TEXTURE_2D, texture_);
}

void texture_2d::get_pixel_value(unsigned int x, unsigned int y, void* pixel_out) const
{
	glReadPixels(x, y, 1, 1, format_, type_, pixel_out);
}
