#version 330 core

//in vec3 ourColor;
in vec3 Normal;
//in vec2 TexCoord;

out vec4 FragColor;

void main()

{
//FragColor = vec4 (ourColor,1.0f);
vec3 color = normalize(Normal) * 0.5 + 0.5;
FragColor = vec4 (1.0f,0.0f,0.0f,1.0f);

}
