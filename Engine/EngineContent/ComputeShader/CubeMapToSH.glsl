#version 430 core
#define CUBEMAP_FACE_SIZE 512


layout (local_size_x = CUBEMAP_FACE_SIZE, local_size_y = CUBEMAP_FACE_SIZE, local_size_z = 1) in;


uniform sampler2D cubemap;
uniform int position;

void main() {

}