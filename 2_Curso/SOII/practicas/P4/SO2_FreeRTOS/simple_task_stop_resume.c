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

#define PRIORITY1    ( tskIDLE_PRIORITY + 2 ) //Prioridade da primeira tarefa, definida como 2 niveis por riba da prioridade (tskIDLE_PRIORITY)
#define PRIORITY2       ( tskIDLE_PRIORITY + 1 )


TaskHandle_t xHandleStopResume; //identificador para a tarefa que será parada e reanudada, declarado a nivel global para que poida ser accedido dende a función vStopResume

static void vASimpleTask( void * pvParameters ){
	configASSERT( ( *( int *) pvParameters ) > 1 );
	int delay = *(int*) pvParameters;
	const TickType_t xDelay = delay / portTICK_PERIOD_MS;
	for(;;)
	{
		console_print( "Tarefa %s con retraso %d\n",pcTaskGetName(NULL),delay );
		vTaskDelay(xDelay);
	}
}

//Función que se encargará de parar e reanudar a tarefa S1
static void vStopResume( void * pvParameters ){ //A función recibe un parámetro que indica o retraso entre cada acción de parar ou reanudar
	configASSERT( ( *( int *) pvParameters ) > 1 ); //valor apuntado debe ser maior ca 1
	int delay = *(int*) pvParameters; //transformamos o void* no tipo de dato orixinal (int)
	const TickType_t xDelay = delay / portTICK_PERIOD_MS;
	for(;;)
	{
		vTaskDelay(xDelay); //agardamos o tempo especificado antes de realizar a acción de parar ou reanudar
		console_print( "Reanudando %s\n",pcTaskGetName(xHandleStopResume));//indicamos o nome da tarefa que se vai reanudar, usando o identificador para obter o nome da tarefa
		vTaskResume(xHandleStopResume); //reanudamos a tarefa usando o identificador
		vTaskDelay(xDelay); //agardamos o tempo especificado
		console_print( "Parando %s\n",pcTaskGetName(xHandleStopResume));
		vTaskSuspend(xHandleStopResume); //paramos a tarefa usando o identificador. A tarefa permanecerá parada ata que se reanude dende esta mesma función
	}
}

void main_blinky( void )
{
		int delay1 = 500;
		int delay2 = 1000;
		int delay3 = 5000; //retraso para a tarefa vStopResume, que indica cada canto tempo se vai parar ou reanudar a tarefa S1
		TaskHandle_t xHandle1 = NULL;
		TaskHandle_t xHandle2 = NULL;
		xTaskCreate( vASimpleTask,             
                     "S1",                            
                     configMINIMAL_STACK_SIZE, 
                     (void *) &delay1, 
                     PRIORITY1,
                     &xHandle1); 
		
        xHandleStopResume = xHandle1;

        xTaskCreate( vASimpleTask, "S2", configMINIMAL_STACK_SIZE, (void *) &delay2, PRIORITY2, &xHandle2);
        xTaskCreate( vStopResume, "Stopper", configMINIMAL_STACK_SIZE, (void *) &delay3, PRIORITY2, NULL);

        vTaskStartScheduler(); //Iniciamos o planificador, que comezará a executar as tarefas creadas.

    for( ; ; )
    {
    }
}