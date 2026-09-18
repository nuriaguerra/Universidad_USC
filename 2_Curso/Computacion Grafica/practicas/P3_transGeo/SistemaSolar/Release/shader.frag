#version 330 core

// ============================================================
// shader.frag - Fragment Shader del Sistema Solar
// ============================================================
// Color plano: simplemente pintamos el color del objeto.
// ============================================================

in vec3 fragColor;  // color recibido del vertex shader

out vec4 FragColor;

void main()
{
    FragColor = vec4(fragColor, 1.0);
}
