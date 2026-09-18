/*
 * prod.c - Productor para o problema produtor-consumidor con paso de mensaxes
 *
 * Uso: ./prod <ficheiro_entrada> <T_microsegundos>
 *   T_microsegundos  : tempo máximo de espera aleatoria entre lecturas (en µs)
 *
 * Compilación: gcc -o prod prod.c -lrt
 *
 * Este proceso lee caracteres dun ficheiro e envíaos ao consumidor a través
 * de dúas colas de mensaxes POSIX:
 *     - /ALMACEN1: cola de Produtor -> Consumidor (envío de elementos)
 *     - /ALMACEN2: cola de Consumidor -> Produtor (devolución de "ocos baleiros")
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mqueue.h>   //Para mq_open, mq_send, mq_receive, mq_close, mq_unlink
#include <fcntl.h>    //Para O_CREAT, O_WRONLY, O_RDONLY
#include <sys/stat.h>  //Para os permisos
#include <unistd.h>  //Para usleep
#include <time.h>  //Para srand/rand


#define MAX_BUFFER 5 //Tamaño máximo do buffer

#define COLA_PROD_A_CONS  "/ALMACEN1"   //Produtor envía elementos ao consumidor
#define COLA_CONS_A_PROD  "/ALMACEN2"   //Consumidor devolve ocos baleiros ao produtor

mqd_t almacen1;  //Cola de entrada de mensajes para el produtor
mqd_t almacen2;  //Cola de entrada de mensajes para el consumidor


void productor(FILE *ficheiro, int T) {
    char item;   //Carácter lido do ficheiro
    char msg_vacia;  //Mensaxe baleira recibida do consumidor

    while ((item = fgetc(ficheiro)) != EOF) { //lemos caracter a caracter ata chegar ao EOF

        /* Esperamos recibir un "oco baleiro" do consumidor
         * mq_receive bloquea se a cola está baleira, se non hai ocos libres)
        */

        /* Esperamos recibir un "oco baleiro" do consumidor
         * mq_receive bloquea se a cola está baleira, se non hai ocos libres)
        */
        if (mq_receive(almacen2, //descriptor da cola de mensaxes de entrada
            &msg_vacia, //buffer onde se almacena a mensaxe recibida
            sizeof(char), //tamaño máximo da mensaxe a recibir
            NULL) == -1) { //non importa a prioridade da mensaxe
            perror("mq_receive (produtor)");
            exit(EXIT_FAILURE);
        }

        if (T > 0) { //simulamos o tempo de producción con espera aleatoria só se T é positivo
            usleep(rand() % (T + 1)); //xera un número aleatorio entre 0 e T 
        }

        //Enviamos o elemento ao consimidor a traves de almacen1
        if (mq_send(almacen1, //descriptor da cola de mensaxes de saída
            &item, //puntero á mensaxe a enviar (o carácter)
            sizeof(char), //tamaño da mensaxe
            0) == -1) { //prioridade da mensaxe (0 = mínima)
            perror("mq_send (produtor)");
            exit(EXIT_FAILURE);
        }

        printf("O productor envia: '%c'\n", item);
    }

    if (mq_receive(almacen2, &msg_vacia, sizeof(char), NULL) == -1) { 
        //Esperamos recibir un oco do consumidor antes de enviar o sinal de fin
        perror("mq_receive (produtor - fin)");
        exit(EXIT_FAILURE);
    }
    char fin = '\0'; //Enviamos '\0' para indicar ao consumidor que rematamos
    if (mq_send(almacen1, &fin, sizeof(char), 0) == -1) { //Enviamos o sinal ao consumidor
        perror("mq_send (produtor - fin)");
        exit(EXIT_FAILURE);
    }
    printf("O productor envia: '%c'\n", fin);
}

int main(int argc, char *argv[]) {

    //Comprobamos os argumentos de entrada
    if (argc != 3) {
        fprintf(stderr, "Uso: %s <ficheiro_entrada> <T_microsegundos>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    //Abrimos o ficheiro de entrada en modo lectura
    FILE *ficheiro = fopen(argv[1], "r");
    if (ficheiro == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    //Tempo máximo de espera aleatoria entre producción de items (en microsegundos)
    int T = atoi(argv[2]);

    //Semente para a xeración de números aleatorios
    srand(time(NULL));

    //Atributos da cola de mensaxes
    struct mq_attr attr;
    attr.mq_maxmsg  = MAX_BUFFER; //Número máximo de mensaxes na cola
    attr.mq_msgsize = sizeof(char); //Tamaño de cada mensaxe (un carácter)

    //Borramos os buffers de entrada por se existían dunha execución previa
    mq_unlink(COLA_PROD_A_CONS);
    mq_unlink(COLA_CONS_A_PROD);

    //Apertura dos buffers
    almacen1 = mq_open(COLA_PROD_A_CONS, O_CREAT | O_WRONLY, 0777, &attr); // só escritura O_WRONLY
    almacen2 = mq_open(COLA_CONS_A_PROD, O_CREAT | O_RDONLY, 0777, &attr); // só lectura O_RDONLY

    //Comprobamos que se abriron correctamente
    if ((almacen1 == -1) || (almacen2 == -1)) {
        perror("mq_open");
        fclose(ficheiro);
        exit(EXIT_FAILURE);
    }

    printf("Productor iniciado. Ficheiro: '%s', T_max=%d microsegundos\n", argv[1], T);
    printf("Colas abertas en productor: '%s' (envío) e '%s' (recepción de ocos)\n", COLA_PROD_A_CONS, COLA_CONS_A_PROD);

    productor(ficheiro, T); //funcion para producir os elementos e enviarlos ao consumidor

    //Pechamos as colas de mensaxes
    mq_close(almacen1);
    mq_close(almacen2);

    //Pechamos o ficheiro de entrada
    fclose(ficheiro);

    printf("Productor rematou. Todas as mensaxes enviadas.\n");
    exit(EXIT_SUCCESS);
}

