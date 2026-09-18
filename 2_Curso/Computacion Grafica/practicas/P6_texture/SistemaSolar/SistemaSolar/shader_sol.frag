#version 330 core
// =============================================================
//  shader_sol.frag
// =============================================================

in  vec3 fragColor;
out vec4 FragColor;

void main()
{
    FragColor = vec4(fragColor, 1.0);
}
