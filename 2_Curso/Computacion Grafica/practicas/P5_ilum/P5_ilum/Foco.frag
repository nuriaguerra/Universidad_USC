#version 330 core
out vec4 FragColor;

in vec3 Normal;  
in vec3 FragPos;
 
uniform vec3 viewPos; 
uniform vec3 lightPos; 
uniform vec3 lightColor;
uniform vec3 objectColor;
float spotCutoff = 50.0;


void main()
{
   
	

vec3 ld = normalize(-lightPos);
vec3 fd = normalize (vec3((FragPos - lightPos)));
 if (acos(dot(fd,ld)) <radians(15.0)) {
    
	//Poner el codigo de iluminacion
	
}

 

