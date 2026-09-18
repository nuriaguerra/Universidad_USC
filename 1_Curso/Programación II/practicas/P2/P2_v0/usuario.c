#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "usuario.h"

/*Función para verificar que o correo introducido non exista na lista de usuarios rexistrados*/
int verificarEmail (TLISTA l, const char *email){
    TPOSICION p; //creamos unha variable para unha posición da lista, isto permitiranos recorrer a lista
    Usuario u; //declaramos a variable u, unha estrutura que contén os datos do usuario
    p =  primeroLista (l); //Adxudicamos como valor inicial da posición o primeiro elemento da lista que queremos comparar co introducido polo usuario
    while (p != finLista (l)){ //mentres que a posición sexa distinto do fin da lista debemos asignar á estrutura usuario todos os valores dos usuarios previamente rexistrados
        recuperarElementoLista (l, p, &u); //recordar que recuperarElementoLista(TLISTA l, TPOSICION p, TIPOELEMENTOLISTA *e)
        //pasamos &u e non &u.email porque TIPOELEMENTOLISTA espera a dirección dunha estrutura e non dun array de carateres como sería no caso de &u.email
        if (strcmp(u.email, email)== 0) //strcmp serve para comparar dous arrays, se son iguais devolverá un 0
        // se o email introducido polo usuario é igual ao email do usuario que estamos a comparar, indicamos cun 0 que o email xa existe
            return 0;
        p= siguienteLista (l, p); //se non atopamos o email, seguimos buscando na lista pasando á posición do seguinte elemento
    }
    return 1; //O email non existe previamente no rexistro de usuarios
}


/*Función para verificar que o correo posua unha @ e que este elemento non sexa o primeiro*/
int validarEmail(const char *email) {
    int tam = strlen(email); //adxudicamos á variable tam o tamaño do array email
    int posArroba = -1; // Inicializamos a posición da @ a -1, desta forma indicamos que non foi atopada
    
    for (int i = 0; i < tam; i++) { //recorremos o array email 
        if (email[i] == '@') {
            posArroba = i; // gardamos a posición da @ unha vez foi atopada
            break; // Saímos do bucle, xa que non necesitamos seguir buscando
        }
    }
    
    // Validamos que haxa, polo menos, 3 caracteres antes e 3 despois da @, desta forma impedimos que a arroba esté no principio ou no final
    if (posArroba >= 3 && (tam - posArroba) >= 3) {
        return 0; // Válido
    }
    
    return 1; // Inválido
}

/*Función para eliminar o salto de liña e de retorno*/
void _strip_line(char *buffer) {  //Pasamos char e non const char porque queremos modificar o buffer
    buffer[strcspn(buffer, "\r\n")] = '\0';  // Eliminar salto de línea ou caracteres de retorno
    //strcspn devolve a posición do primeiro carácter que coincide co segundo parámetro e substituímolo por carácter nulo ('\0'), indicando o final da cadea
}

/*Función para cargar usuarios dende o ficheiro e poder lelos*/
void lerUsuariosFicheiro(TLISTA *l, const char *nomeFichero) {
    FILE *f = fopen(nomeFichero, "r"); // Abrimos o ficheiro que imos empregar en modo lectura "r"
    if (f == NULL) { //Comprobamos que o ficheiro exista
        f = fopen(nomeFichero, "w"); // Creamos o ficheiro baleiro, con "w" 
        
        if (f== NULL) { //Comprobamos que se creou correctamente e non ocorreu nngun erro
            printf("Erro: Non se puido crear o ficheiro correctamente.\n");
            return;
        }
        fclose(f); // Pechamos o ficheiro
    } 

    char buffer[300]; //Creamos un buffer para almacenar os datos de cada liña do ficheiro
    Usuario u; // Creamos un usuario para almacenar os datos que imos ler do ficheiro
    char contrasinal[C_MAX]; // Creamos un array para almacenar o contrasinal que será un char por estar descifrado

    fgets(buffer, sizeof(buffer), f); // Lemos a cabeceira e descartámola

    while (fgets(buffer, sizeof(buffer), f) != NULL) { //Le un máximo de sizeof(buffer)-1 caracteres e engade un carácter nulo ('\0') ao final
        //fgets devolve NULL se se atopa co final do ficheiro ou se ocorre un erro

        //Sería incorrecto poñer while (fgets(buffer, sizeof(buffer), f) ==1)porque fgets non devolve 1 ao ter éxito, senón que devolve un punteiro.
        
        _strip_line(buffer);  // Eliminamos os saltos de liña adicionais

       // Lemos os campos do CSV, ignorando as comillas dobres
        if (sscanf(buffer, "\"%[^\"]\",\"%[^\"]\",\"%[^\"]\",%d,\"%[^\"]\",%hu", u.email, u.nome, 
            u.apelidos, &u.idade, contrasinal, &u.cifrado) == 6) { //Lense todos os campos correctamente
            
            cadena2clave (&u.contrasinal, contrasinal, u.cifrado); // Creamos a clave cifrada
            insertarElementoLista(l, finLista(*l), u); // Insertamos o usuario polo final da lista
        }
    }

    fclose(f);
}

/*Gardar usuarios no ficheiro ao rematar*/
void gardarUsuariosFicheiro(TLISTA l, const char *nomeFichero) {
    FILE *f = fopen(nomeFichero, "w"); // Abrimos o ficheiro en modo escritura "w" xa que queremos gardar datos
    if (f== NULL) { //Comprobamos que se creara correctamente
        printf("Error ao gardar usuarios no fichero, non existe o ficheiro.\n");
        return;
    }

    TPOSICION p; // Creamos un punteiro para percorrer a lista
    Usuario u; // Creamos un usuario para almacenar os datos que imos gardar no ficheiro
    char contrasinal2Texto[50]; //Creamos un array para almacenar o contrasinal descifrado
    p = primeroLista(l); // Adxudicamos a posición inicial do punteiro ao primeiro elemento da lista
    
    fprintf(f, "\"Email\",\"Nome\",\"Apelidos\",Idade,\"Contrasinal\",\"Cifrado\"\n"); // Escribimos a cabeceira do CSV

    // Escribimos os datos dos usuarios no arquivo
    while (p != finLista(l)) {
        recuperarElementoLista(l, p, &u); // Recuperamos os datos do usuario na posición p
        clave2cadea(u.contrasinal, contrasinal2Texto); // Convertimos a clave difrada en texto

        fprintf(f, "\"%s\",\"%s\",\"%s\",%d,\"%s\",%hu\n", u.email, u.nome, u.apelidos, 
            u.idade, contrasinal2Texto, u.cifrado); // Escribimos os datos


        p = siguienteLista(l, p); // Pasamos á seguinte posición da lista
    }

    fclose(f);
}


void darAltaUsuario (TLISTA *l){
    Usuario novoUsuario; // Creamos un novo usuario para almacenar os datos que imos introducir

    printf ("Introduza o correo do usuario: ");
    scanf("%s", novoUsuario.email);

    //comprobar que ten unha @, e ten antes dela polo menos 3 letras antes e 3 letras despois (por exemplo).
    if (validarEmail(novoUsuario.email) == 1) {
        printf("Correo non válido. Debe conter unha '@' e ter polo menos 3 letras antes e 3 despois.\n");
        return;
    } if (esListaVacia(*l) == 0) { //se a lista non está baleira, comprobamos que o correo non exista
        if (verificarEmail(*l, novoUsuario.email) == 0) {
            printf("O correo xa está rexistrado, probe novamente.\n");
            return;
        }
    }

    printf ("Introduza o nome do usuario: ");
    scanf("%s", novoUsuario.nome);
    getchar();  // limpa o salto de liña deixado por scanf /n, que non será lido por fgets

    printf("Introduza os apelidos do usuario: ");
    fgets(novoUsuario.apelidos, sizeof(novoUsuario.apelidos), stdin);
    //fgets (onde se almacena, o tamaño do buffer, o ficheiro de entrada (corresponde case sempre co teclado))

    novoUsuario.apelidos[strcspn(novoUsuario.apelidos, "\n")] = '\0'; // Eliminar o salto de liña que poida quedar
    //Substituíndo o salto de liña por un carácter nulo ('\0'), e strcspn devolve a posición do primeiro salto de liña
    
    printf ("Introduza a idade do usuario: ");
    scanf("%d", &novoUsuario.idade);

    if (novoUsuario.idade < 18){ // Comprobamos que o usuario sexa maior de idade
        printf("ERROR: O usuario debe ser maior de idade.");
        return;
    }
    char contrasinal[50]; // Creamos un array para almacenar o contrasinal que introducirá o usuario
    printf("Introduza o contrasinal: ");
    scanf("%s", contrasinal);
    printf("Introduza o número de cifrado: ");
    scanf("%hu", &novoUsuario.cifrado);
    cadena2clave(&novoUsuario.contrasinal, contrasinal, novoUsuario.cifrado); //Creamos a clave cifrada

    // Insertamos o novo usuario na lista polo final
    insertarElementoLista(l, finLista(*l), novoUsuario);
    printf ("Usuario rexistrado con éxito.\n");
}

void darBaixaUsuario (TLISTA *l){
    char email [E_MAX]; // Creamos un array para almacenar o correo dado polo usuario
    printf ("Introduza o correo do usuario que se desexa eliminar: ");
    scanf ("%s", email);

    TPOSICION p = primeroLista(*l); // Adxudicamos a posición inicial do punteiro ao primeiro elemento da lista
    TPOSICION ant = p; // Creamos un punteiro para almacenar a posición anterior do punteiro p, xa que a función suprimirElementoLista elimina o nodo seguinte a p, non o propio p
    Usuario u; // Creamos un usuario para almacenar os datos que imos recuperar da lista

    if (esListaVacia(*l)) { // Comprobamos que a lista non estea baleira xa que non se poden eliminar usuarios
        printf("A lista de usuarios está baleira, non se pode eliminar ningún usuario.\n");
        return;
    }
    while (p != finLista(*l)){
        recuperarElementoLista (*l, p, &u); // Recuperamos os datos do usuario na posición p
        if (strcmp (u.email, email)== 0){ // Comprobamos se o correo do usuario coincide co que introducimos

            if (compruebaclave(u.contrasinal, 0)){ // Comprobamos que o contrasinal introducido sexa correcto
                suprimirElementoLista (l, ant); // Eliminamos o usuario da lista
                printf("O usuario foi eliminado con éxito.\n");
            } else {
                printf ("Contrasinal incorrecto, non se puido eliminar o usuario. \n");
            }
            return;            
        }
        ant = p; // Gardamos o actual como "anterior"
        p = siguienteLista (*l, p); // Pasamos á seguinte posición da lista
    }
    printf("O usuario con ese correo non foi atopado.\n");
}
