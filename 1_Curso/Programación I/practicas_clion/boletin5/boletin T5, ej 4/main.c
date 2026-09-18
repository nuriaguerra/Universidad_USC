/*Creade un programa que lea un nome de arquivo e o almacene nunha estrutura con (só) dous
campos: un para o nome base, e outro para a extensión. O nome do arquivo debe pasarse por
liña de comandos (sen separacións entre nome e extensión), e a estrutura debe pasárselle como
argumento a unha función que abra ese arquivo e imprima o seu contido por pantalla. A función ten
que manexar os casos de nomes de arquivos con extensión e sen ela, hai que probala nos dous
casos: cun arquivo que teña nome sen extensión, e outro arquivo que teña nome máis extensión.*/

#include <stdio.h>
typedef struct{
    char nombre[100];
    char extension[10];
}Campos;

void Separar_nombre_extension(char *nombrecompleto, Campos*campo){
    int i = 0, j=0, posicionP = -1;
    //se busca la posicion del ultimo punto
    while(nombrecompleto[i] !='\0'){
        if(nombrecompleto[i] == '.'){
            posicionP = i;
        }
        i++;
    }
    //Si encontramos un punto, asignamos al nombre todos los valores hasta este punto.
    if(posicionP != -1){
        for(i=0;i<posicionP;i++){
            campo->nombre[i]= nombrecompleto[i];
        }
        campo->nombre[posicionP] = '\0';  
    
        for(j=0,i = posicionP + 1; nombrecompleto[i]!= '\0';i++,j++){
            campo->extension[j] = nombrecompleto[i];
    
        }
        campo->extension[j] = '\0';
    }
    else{ // Cunado no hay punto:
    
        while(nombrecompleto[i]!= '\0'){
            campo->nombre[i]= nombrecompleto[i];
            i++;
        }
        campo->nombre[i] = '\0';
        campo->extension[0] = '\0';
    }    
}

void guardar_archivo(Campos*campo){
    char nombrecompleto[150];
    int i=0,j=0;
    //hay que restaurar el nombre completo
    while(campo->nombre[i] !='\0'){
        nombrecompleto[i]= campo->nombre[i];
        i++;
    }
    if(campo->extension[0] != '\0'){
        nombrecompleto[i++]= '.';
        while(campo->extension[j] != '\0'){
            nombrecompleto[i++]=campo->extension[j++];
        }
    
    }
    nombrecompleto[i] = '\0'; // para terminar la cadena
    
    //ABRIMOS EL ARCHIVO
    
    FILE*archivo = fopen(nombrecompleto,"r");
    if (archivo==NULL){
        printf("Error al abrir el archivo");
        return;
    }
    printf("El archivo '%s'",nombrecompleto);
    
    char c;
    while((c = fgetc(archivo) != EOF )){
        putchar(c);
    }
    fclose(archivo);

}

int main(int argc, char** argv) {
    char nombrearch[150];
    printf("Introduzca el nombre del archivo:");
    scanf("%s",nombrearch);
    
    Campos mi_arch;
    
    Separar_nombre_extension(nombrearch,&mi_arch);
    
    printf("Nombre base: %s\n", mi_arch.nombre);
    if (mi_arch.extension[0] != '\0') {
        printf("Extensión: %s\n", mi_arch.extension);
    } else {
        printf("El archivo no tiene extensión.\n");
    }

    // Mostrar el contenido del archivo
    guardar_archivo(&mi_arch);
        
    
    return 0;
}