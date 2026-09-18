#version 330 core
//gl_Position = vec4(aPos.x + 0.25, aPos.y, aPos.z, 1.0);

layout (location = 0) in vec3 aPos;



void main()
{
   gl_Position = vec4(aPos, 1.0);
}