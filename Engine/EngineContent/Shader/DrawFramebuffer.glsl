//[vertex]
layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aUv;

out vec2 TexCoords;

void main()
{
    gl_Position = vec4(aPos.x, aPos.y, 0.0, 1.0);
    TexCoords = aUv;
}

//[fragment]
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D framebuffer_texture;

void main()
{
    vec3 final_color = vec3(texture(framebuffer_texture, TexCoords));
    FragColor = vec4(final_color, 1.0);
}