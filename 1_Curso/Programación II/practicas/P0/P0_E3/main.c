/*
 * PROGRAMA PARA CALCULAR LA RAÍZ CUADRADA Y EL MÁXIMO COMÚN DIVISOR DE DOS NÚMEROS ENTEROS
 * PEDIDOS AL USUARIO/A POR TECLADO.
 *
 * OBJETIVO: DEPURAR USANDO LAS HERRAMIENTAS DE VS CODE. 
 * EL PROGRAMA TIENE COMO MÍNIMO SEIS ERRORES. DOCUMENTAR LAS CORRECCIONES 
 * INTRODUCIDAS, PONIENDO UN COMENTARIO CON LA SENTENCIA INCORRECTA AL
 * LADO DE LA SENTENCIA CORREGIDA
 * 
 * PRUEBAS: USAR LOS SIGUIENTES CASOS PASANDOLOS TANTO COMO ARGUMENTOS COMO DEJANDO QUE EL PROGRAMA PIDA LOS VALORES
 * 10 2 (sqrt=3.162278, gcd=2)
 * 2 10 (sqrt=1.414214, gcd=2)
 * 49 7 (sqrt=7., gcd=7)
 * -5 1 (sqrt no existe por ser negativo, gcd=1)
 * -5 -3 (sqrt no existe por ser negativo, gcd=1)
 * 3 0  (sqrt=1.732051, gcd=3)
 * 0 10 (sqrt=0.000977, gcd=10) // La raíz cuadrada de 0 es 0, pero el método de Newton es un método estimado. Podéis comprobarlo jugando con el parámetro margen
 * 0 0 (sqrt=0.000977, gcd=0)
 */

/* a) Corregir los errores comentando la línea incorrecta y poniendo la incorrecta a continuación
 * b) Fija un breakpoint e inicia la ejecución en modo depuración ¿Qué sucede al ejecutar paso a paso
 *    (botón “Step into” [F11]) la sentencia donde se invoca la función sqrt()?
 *    RESPUESTA: Entra na función sqrt e amosa as instrucións paso a paso que vai dando para calcular a raiz cadrada.
 * 
 * c) Al llegar a la función sqrt(), utiliza el botón “STEP OVER” [F10]  en  lugar  del  botón  “Step into” [F11]
 *   ¿Qué  diferencias observas frente a la ejecución del apartado b?
 *   RESPUESTA: Execútase a función sqrt nun único paso e salta directamente a seguinte liña do main.
 * 
 * d) Repite la ejecución en modo depuración visualizando todas las variables. 
 *    Indica qué sucede con la ventana de variables cuando el flujo del programa continúa DENTRO de la función
 *    Justifica la información que aparece en la solapa "Call Stack"
 *    RESPUESTA: Amósanos o funcionamento da pila/stack, onde as funcións vanse engadindo na parte superior a 
 *    medida que son chamadas, e unha vez rematan desaparecen en orde inversa a súa aparición.
 * 
 * */

#include <stdio.h>
#include <stdlib.h>
#include "operaciones.h"

int main(int argc, char** argv) {

    int a, b;
    float s;
    int g; //debemos cambiar float g por int g, xa que o gcd devolverá un enteiro
    
    if (argc == 1){ //en argc debe aparecer como mínimo o nome do executable polo tanto cambiamos (argc == 0) por argc == 1))
        printf("Introduce dos números enteros: ");
        scanf("%d%d", &a, &b); //"a" está definido como enteiro, non como float, polo que deberemos empregar %d%d en lugar de %f%d.
        //Ademáis, deberemos pasarlle a dirección de memoria de "a" e non a varriabe, quedando ("%d%d", &a, &b) en lugar de ("%f%d", a, &b)
    } else {
        a = atoi(argv[1]); //para asinarlle estes valores a "a" e "b", deberemos convertir as cadeas de caracteres a enteiros, empregando atoi(). Quedando a = atoi(argv[0]) en lugar de a = argv[0]
        b = atoi(argv[2]); //engadimos atoi() para convertilo a enteiro, quedando b = atoi(argv[1]) en lugar de b = argv[1] 
    } //ademais hai que cambiar argv[0] por argv[1] e argv[1] por argv[2], para que ao pasar os datos por argumentos non tome como valor o 0 que está na primeira posición
    
    if (a >= 0){ //debemos cambiar o maior extricto por un maior igual xa que existe a raiz cadrada de 0
        s = sqrt(a);
        printf("Raíz cuadrada(%d) = %f\n", a, s);
    }else{
        printf("Error raíz: el parámetro (%d) no es un entero positivo\n", a);
    }
        
    g = gcd(a, b);
    printf("Máximo común divisor(%d,%d) = %d\n", a, b, g); //debemos cambiar (%f,%d) = %f\n por %d,%d) = %d\n xa que pasámoslle dous enteiros e a solución devolverá un enteiro
    
    return (EXIT_SUCCESS);
}