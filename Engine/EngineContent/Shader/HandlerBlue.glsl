//[vertex]

void main_u() {
}

//[fragment]
void main_u() {
    gAlbedoSpec = vec4(0,0,0,1);
    gEmissive = vec3(0,0,1);
    gl_FragDepth = 0.0;
}