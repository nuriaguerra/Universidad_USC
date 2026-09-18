#version 330 core
// =============================================================
//  shader_sol.frag  -  Fragment shader del Sol
//
//  El Sol emite su propio color sin calculo de iluminacion.
//  Equivale al shader original del profesor: solo propaga fragColor.
// =============================================================

in  vec3 fragColor;
out vec4 FragColor;

void main()
{
    FragColor = vec4(fragColor, 1.0);
}
