#version 430 core
#define CUBEMAP_FACE_SIZE 16

layout(std430, binding = 10) buffer SHBuffer {
    float test_sh[];
};


layout (local_size_x = CUBEMAP_FACE_SIZE, local_size_y = CUBEMAP_FACE_SIZE, local_size_z = 1) in;

vec2 ws_direction_to_spherical_uv(vec3 direction) {
    vec3 heading = normalize(direction);
    float horizontalRotation_half = acos(normalize(direction.xz).x)*PI_RECIPROCAL * 0.5;
    float verticalRotation = acos(heading.g)*PI_RECIPROCAL;
    return vec2(direction.z < 0 ? horizontalRotation_half:1.0-horizontalRotation_half,verticalRotation);
}


uniform sampler2D cubemap;
uniform int position;

void main() {
    float f = texture(cubemap,vec2(0.4)).r;
    test_sh[0] = f;
}