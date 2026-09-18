#version 330 core

in vec3 vNormal;
in vec3 vFragPos;

out vec4 FragColor;

uniform vec3  colorObj;  // color base del objeto
uniform vec3  luzDir;    // direccion de la luz (normalizada, apunta hacia la escena)
uniform float ambiente;  // factor de luz ambiente [0..1]

void main() {
    vec3  normal = normalize(vNormal);
    float diff   = max(dot(normal, -luzDir), 0.0);
    vec3  color  = colorObj * (ambiente + diff * (1.0 - ambiente));
    FragColor    = vec4(color, 1.0);
}
