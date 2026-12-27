#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform float outlineWidth;

void main()
{
    vec3 extrudePos = aPos + normalize(aNormal) * outlineWidth;
  // outlining effect
    gl_Position = projection * view * model * vec4(extrudePos, 1.0);  //vertex normal extrusion to see borders
                                                                      //cant use scal logic here cause, not simple cubes..!
}
