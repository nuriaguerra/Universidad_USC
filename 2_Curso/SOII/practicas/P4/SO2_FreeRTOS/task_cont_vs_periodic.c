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
#define PRIORITY2       ( tskIDLE_PRIORITY + 1 )

static void vPeriodicTask( void * pvParameters ){
	configASSERT( ( *( int *) pvParameters ) > 1 );
	int delay = *(int*) pvParameters;
	TickType_t xLastWakeTime = xTaskGetTickCount();
	const TickType_t xDelay = pdMS_TO_TICKS(delay);
	for(;;)
	{
		console_print( "Tarefa periódica %s con retraso %d\n",pcTaskGetName(NULL),delay );
		vTaskDelayUntil(&xLastWakeTime,xDelay);
	}
}

//Tarefa de procesamento continuo, non ten chamadas a vTaskDelayUntil, polo que non se bloquea nunca, e sempre ten a CPU, a menos que haxa outra tarefa de maior prioridade
static void vContinuousTask( void * pvParameters ){ //recibe punteiro a cadea de caracteres co nome da tarefa
	char *pcTaskName; //variable local para almacenar o nome da tarefa
	pcTaskName = (char *) pvParameters; //convertemos o void a char* e almacenamos o nome da tarefa
	for(;;)
	{
		/* Imprime mensaxes sen descanso, consumindo todo o tempo de CPU
		* que o planificador lle permita mentres non haxa tarefas de
		* maior prioridade listas. */
		console_print( "Tarefa continua %s\n",pcTaskName);
	}
}

void main_blinky( void )
{
		int delay1 = 3;
		int delay2 = 1000;
		TaskHandle_t xHandle1 = NULL;
		TaskHandle_t xHandle2 = NULL;
		xTaskCreate( vPeriodicTask,             
                     "P1",                            
                     configMINIMAL_STACK_SIZE, 
                     (void *) &delay1, 
                     PRIORITY1,
                     &xHandle1); 

		//Crear tarefas continuas, pasando unha constante de texto como parámetro, que se imprimirá continuamente
        xTaskCreate( vContinuousTask, "C1", configMINIMAL_STACK_SIZE, (void *) "C1", PRIORITY2, &xHandle2);
        xTaskCreate( vContinuousTask, "C2", configMINIMAL_STACK_SIZE, (void *) "C2", PRIORITY2, NULL);

        vTaskStartScheduler();

    for( ; ; )
    {
    }
}