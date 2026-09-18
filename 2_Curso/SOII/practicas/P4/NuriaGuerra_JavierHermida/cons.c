/*
 * cons.c - Consumidor para o problema produtor-consumidor con paso de mensaxes
 *
 * Uso: ./cons <ficheiro_saida> <T_microsegundos>
 *   T_microsegundos  : tempo máximo de espera aleatoria entre lecturas (en µs)
 *
 * Compilación: gcc -o cons cons.c -lrt
 *
 * Este proceso lee caracteres dun ficheiro e envíaos ao consumidor a través
 * de dúas colas de mensaxes POSIX:
 *     - /ALMACEN1: cola de Produtor -> Consumidor (envío de elementos)
 *     - /ALMACEN2: cola de Consumidor -> Produtor (devolución de "ocos baleiros")
 *
 * O consumidor debe iniciarse antes que o produtor, para que
 * as N mensaxes iniciais estean na cola cando o produtor comece.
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

/* Envía N mensaxes baleiras ao produtor (N = MAX_BUFFER ocos libres iniciais)
 * Isto indica ao produtor cantos items pode enviar sen bloquear
*/
void consumidor(FILE *ficheiro, int T) {
    char item; //Carácter recibido do produtor
    char msg_vacia = 0;  //Mensaxe baleira para enviar ao produtor
    int i;

    printf("O consumidor envía %d ocos baleiros iniciais ao produtor...\n", MAX_BUFFER);
    for (i = 0; i < MAX_BUFFER; i++) {
        if (mq_send(almacen2, //descriptor da cola de mensaxes de saída
            &msg_vacia, //puntero á mensaxe a enviar (o carácter)
            sizeof(char), //tamaño da mensaxe
            0) == -1) { //prioridade da mensaxe (0 = mínima)
            perror("error no mq_send do consumidor");
            exit(EXIT_FAILURE);
        }
    }
    printf("Inicialización completa do consumidor. Esperando elementos...\n");

    //consume elementos ata recibir o sinal de fin ('\0')
    while (1) {

        //recibimos un item do produtor
        if (mq_receive(almacen1, &item, sizeof(char), NULL) == -1) {
            perror("mq_receive (consumidor)");
            exit(EXIT_FAILURE);
        }

        //Comprobamos se é o sinal de fin enviado polo produtor
        if (item == '\0') {
            //Devolvemos un oco ao produtor para que el tamén poda rematar
            mq_send(almacen2, &msg_vacia, sizeof(char), 0);
            printf("Sinal de fin recibido polo consumidor. Rematando...\n");
            break;
        }

        //Devolvemos un oco ao produtor para indicar que liberamos un oco do buffer e que pode enviar outro elementos
        if (mq_send(almacen2, &msg_vacia, sizeof(char), 0) == -1) {
            perror("mq_send (consumidor - devolución oco)");
            exit(EXIT_FAILURE);
        }

        //Simulamos o tempo de consumición con espera aleatoria só se T é positivo
        if (T > 0) {
            usleep(rand() % (T + 1));
        }

        //Gardamos o elemento recibido no ficheiro de saída
        fputc(item, ficheiro); //Escribimos o carácter no ficheiro
        fflush(ficheiro);  //Aseguramos que se escriba inmediatamente no disco

        printf("Item consumido polo consumidor: '%c'\n", item);
    }
}


int main(int argc, char *argv[]) {

    //Comprobamos os argumentos de entrada
    if (argc != 3) {
        fprintf(stderr, "Uso: %s <ficheiro_saida> <T_microsegundos>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    //Abrimos o ficheiro de saída onde se gardarán os caracteres recibidos
    FILE *ficheiro = fopen(argv[1], "w");
    if (ficheiro == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    //Tempo máximo de espera aleatoria entre consumicións
    int T = atoi(argv[2]);

    //Semente para os números aleatorios
    srand(time(NULL) + 1);  // +1 para diferenciar do produtor

    //Atributos da cola de mensaxes (deben coincidir cos do produtor)
    struct mq_attr attr;
    attr.mq_maxmsg  = MAX_BUFFER;   // Número máximo de mensaxes na cola
    attr.mq_msgsize = sizeof(char);    // Tamaño de cada mensaxe (un carácter)

    //Abrimos as colas
    almacen1 = mq_open(COLA_PROD_A_CONS, O_CREAT | O_RDONLY, 0777, &attr);
    almacen2 = mq_open(COLA_CONS_A_PROD, O_CREAT | O_WRONLY, 0777, &attr);

    //Comprobamos que se abriron correctamente
    if ((almacen1 == -1) || (almacen2 == -1)) {
        perror("mq_open");
        fclose(ficheiro);
        exit(EXIT_FAILURE);
    }

    printf("Iniciado consumidor. Ficheiro saída: '%s', T_max=%d microsegundos\n", argv[1], T);
    printf("Colas abertas do consumidor: '%s' (recepción) e '%s' (envío de ocos)\n", COLA_PROD_A_CONS, COLA_CONS_A_PROD);

    //chamamos á funcion consumidora para consumir os elementos enviados polo produtor e gardalos no ficheiro de saída
    consumidor(ficheiro, T);

    //Pechamos as colas de mensaxes
    mq_close(almacen1);
    mq_close(almacen2);

    //Borramos as colas de mensaxes para limpar o sistema
    mq_unlink(COLA_PROD_A_CONS);
    mq_unlink(COLA_CONS_A_PROD);

    // Pechamos o ficheiro de saída
    fclose(ficheiro);

    printf("Rematou o consumidor. Todos os items consumidos e gardados.\n");
    exit(EXIT_SUCCESS);
}

