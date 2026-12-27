#version 330 core
out vec4 FragColor;

//uniform vec3 outlineColor;
uniform vec4 color;

void main()
{
    //FragColor = vec4(outlineColor, 1.0);
    //refelction
    FragColor = color;
}