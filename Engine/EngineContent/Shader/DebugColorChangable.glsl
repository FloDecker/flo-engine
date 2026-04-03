//[vertex]

void main_u() {
}

//[fragment]

uniform vec3 color;
void main_u() {
    gEmissive = color;
}