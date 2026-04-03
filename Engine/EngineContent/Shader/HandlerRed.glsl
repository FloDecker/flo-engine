//[vertex]

void main_u() {
}

//[fragment]
void main_u() {
    gAlbedoSpec = vec4(0,0,0,1);
    gEmissive = vec3(1,0,0);
    gl_FragDepth = 0.0;
} 