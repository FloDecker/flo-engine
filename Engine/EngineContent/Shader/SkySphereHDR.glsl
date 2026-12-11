//[vertex]
void main_u() {
}

//[fragment]
#define PI 3.14159
#define PI_RECIPROCAL 0.31830988618379067153
float SKY_SPHERE_SCALE = 512.0;
float SKY_INTENSITY = 4.0f;

uniform sampler2D hdr_texture;

vec2 ws_direction_to_spherical_uv(vec3 direction) {
    vec3 heading = normalize(direction);
    float horizontalRotation_half = acos(normalize(direction.xz).x)*PI_RECIPROCAL * 0.5;
    float verticalRotation = acos(heading.g)*PI_RECIPROCAL;
    return vec2(direction.z < 0 ? horizontalRotation_half:1.0-horizontalRotation_half,verticalRotation);
}


void main_u() {

    vec2 uv = ws_direction_to_spherical_uv(pos_ws);
    gEmissive = texture(hdr_texture,uv).rgb;
    //gEmissive = vec3(uv.x);
    gAlbedoSpec = vec4(0.0,0.0,0.0, 1.0);
}