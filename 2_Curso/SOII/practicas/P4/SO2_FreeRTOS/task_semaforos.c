/*
 * NOTE:  Console input and output relies on Linux system calls, which can
 * interfere with the execution of the FreeRTOS Linux port. This demo only
 * uses Linux system call occasionally. Heavier use of Linux system calls
 * may crash the port.
 */

#include <stdio.h>
#include <pthread.h>

/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "semphr.h"

/* Local includes. */
#include "console.h"

#define PRIORITY1    ( tskIDLE_PRIORITY + 2 )
#define PRIORITY2    ( tskIDLE_PRIORITY + 1 )

// Settings
#define BUF_SIZE 5 //Tamaño 
#define NUM_PROD_TASKS 5	// Numero de tarefas produtoras
#define NUM_CONS_TASKS 3	// Numero de tarefas consumidoras
#define NUM_ESCRITURAS 3 // Numero de veces que cada produtor escribirá en el buffer

// Globals
static int buf[BUF_SIZE];             	// Buffer compartido
static int cabeza = 0;               	// Indice para escribir no buffer
static int cola = 0;                  	// Indice para ler do buffer
static SemaphoreHandle_t mutex;       	// Mutex para exclusión mutua no acceso ao buffer
static SemaphoreHandle_t sem_baleiro;  	// Semáforo para controlar o buffer baleiro
static SemaphoreHandle_t sem_cheo;  	// Semáforo para controlar o buffer cheo
static int values[NUM_PROD_TASKS];  // Array para pasar os valores aos produtores


//*****************************************************************************
// Tasks

// Produtor: escribir uno buffer compartido
void produtor(void *parameters) {

  //valor que o produtor escribirá no buffer, pasado como parámetro e convertido a int
  int num = *(int *)parameters;

  // bucle para escribir no buffer NUM_ESCRITURAS veces cada produtor e imprimir o que escribiu e onde
  for (int i = 0; i < NUM_ESCRITURAS; i++) {

    /* Espera ata que exista un oco libre no buffer, se o buffer está cheo, a tarefa queda bloqueada.
    * Cando hai espazo, o semáforo decreméntase e a tarefa pode continuar para escribir no buffer compartido. 
    * 
    * portMAX_DELAY é unha constante de FreeRTOS que indica espera indefinida, 
    * a tarefa queda bloqueada ata que o recurso estea dispoñible. */
    xSemaphoreTake(sem_baleiro, portMAX_DELAY);

    /* Intenta obter o mutex para acceder ao recurso compartido de forma exclusiva. Se outra tarefa xa ten o mutex,
    * a tarefa actual queda bloqueada ata que sexa liberado. */
    xSemaphoreTake(mutex, portMAX_DELAY);
    buf[cabeza] = num;// Escribe o número no buffer na posición indicada por cabeza
    printf("Tarefa %s escribiu %d en %d\n",pcTaskGetName(NULL),num,cabeza);
    cabeza = (cabeza + 1) % BUF_SIZE; // Incrementa o índice cabeza de forma circular para apuntar á próxima posición de escritura no buffer
    xSemaphoreGive(mutex); // Libera o mutex para que outras tarefas poidan acceder ao recurso compartido

    /* Indica que hai un novo elemento no buffer incrementando o semáforo de cheo, se hai tarefas bloqueadas 
    * esperando por este semáforo, unha delas será desbloqueada para ler do buffer. */
    xSemaphoreGive(sem_cheo);
    
    //vTaskDelay(1000 / portTICK_PERIOD_MS);
  }

  vTaskDelete(NULL);
}

// Consumidor: ler continuamente do buffer compartido
void consumidor(void *parameters) {

  int val;

  // Ler do buffer
  while (1) {

    /* Agarda a que haxa un elemento no buffer, se o buffer está baleiro, a tarefa queda bloqueada ata que un produtor escriba algo.
     * e incremente o semáforo de cheo. Cando hai un elemento, o semáforo decreméntase e a tarefa pode continuar para ler do buffer compartido.
     */
    xSemaphoreTake(sem_cheo, portMAX_DELAY);

    /* Intenta obter o mutex para acceder ao recurso compartido de forma exclusiva. Se outra tarefa xa ten o mutex,
     * a tarefa actual queda bloqueada ata que sexa liberado.
     */
    xSemaphoreTake(mutex, portMAX_DELAY);
    val = buf[cola]; //le o valor do buffer na posición indicada por cola
    printf("Tarefa %s leu %d de %d\n", pcTaskGetName(NULL), val, cola);
    cola = (cola + 1) % BUF_SIZE; // Incrementa o índice cola de forma circular para apuntar á próxima posición de lectura no buffer
    xSemaphoreGive(mutex);

    /* Indica que hai un novo oco no buffer incrementando o semáforo de baleiro, se hai tarefas bloqueadas esperando por este semáforo, 
     * unha delas será desbloqueada para escribir no buffer.
     */
    xSemaphoreGive(sem_baleiro);
    
    //vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}

void main_blinky( void )
{
		
	char task_name[configMAX_TASK_NAME_LEN];

	  // Create mutexes and semaphores before starting tasks
	  mutex = xSemaphoreCreateMutex();
	  sem_baleiro = xSemaphoreCreateCounting(BUF_SIZE, BUF_SIZE);
	  sem_cheo = xSemaphoreCreateCounting(BUF_SIZE, 0);

	  printf("Semáforos creados\n");
	  // Crear produtores
	  for (int i = 0; i < NUM_PROD_TASKS; i++) {
		sprintf(task_name, "Produtor %i", i);
		values[i] = i; //para pasar o parámetro, como non se inicia todavía o task, e se pasa por referencia, cando se inicien toman todos o valor final de i. O podes probar.
		xTaskCreate(produtor,
					task_name,
					configMINIMAL_STACK_SIZE,
					(void *)&(values[i]),
					PRIORITY1,
					NULL);
	  }

	  // Crear consumidores
	  for (int i = 0; i < NUM_CONS_TASKS; i++) {
		sprintf(task_name, "Consumi. %i", i);
		xTaskCreate(consumidor,
					task_name,
					configMINIMAL_STACK_SIZE,
					NULL,
					PRIORITY1,
					NULL);
	  }
	  // Avisar de que todo creado
	  xSemaphoreTake(mutex, portMAX_DELAY);
	  printf("Todas as tarefas creadas\n");
	  xSemaphoreGive(mutex);

	  vTaskStartScheduler();
  	
    for( ; ; )
    {
    	// Non facer nada
    	vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}