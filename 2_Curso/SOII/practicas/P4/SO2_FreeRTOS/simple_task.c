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

static void vASimpleTask( void * pvParameters ){
	configASSERT( ( *( int *) pvParameters ) > 1 ); //comproba que o valor apuntado polo parámetro sexa maior ca 1. Se a condición falla, a execución detense
	int delay = *(int*) pvParameters; //transformamos o void* no tipo de dato orixinal (int)
	const TickType_t xDelay = delay / portTICK_PERIOD_MS; //convertemos o retraso en milisegundos a ticks do sistema. portTICK_PERIOD_MS é o número de milisegundos por tick, definido na configuración do FreeRTOS
	for(;;) //Bucle infinito para que a tarefa siga executándose
	{
		console_print( "Tarefa %s con retraso %d\n",pcTaskGetName(NULL),delay );
		vTaskDelay(xDelay); //bloquease a tarefa durante o número de ticks especificado en xDelay
	}
}

//Función principal que se executa ao iniciar o programa
void main_blinky( void )
{
		int delay1 = 500; //retraso en milisegundos para a primeira tarefa
		int delay2 = 1000; //retraso en milisegundos para a segunda tarefa
		TaskHandle_t xHandle1 = NULL; //identificador para a primeira tarefa, inicializado a NULL
		TaskHandle_t xHandle2 = NULL;
		xTaskCreate( vASimpleTask,      //punteiro a función que implementa a tarefa       
                     "S1", //nome da tarefa, usado para identificación e depuración    
                     configMINIMAL_STACK_SIZE, //tamaño da pila asignada á tarefa
                     (void *) &delay1, //parámetro pasado á tarefa, neste caso un punteiro a delay1 convertido a void*
                     PRIORITY1, //prioridade da tarefa
                     &xHandle1);  //punteiro a identificador onde se almacenará o identificador da tarefa creada

        xTaskCreate( vASimpleTask, "S2", configMINIMAL_STACK_SIZE, (void *) &delay2, PRIORITY2, &xHandle2);

        vTaskStartScheduler(); //inicia o planificador de tarefas
    for( ; ; )
    {
    }
}