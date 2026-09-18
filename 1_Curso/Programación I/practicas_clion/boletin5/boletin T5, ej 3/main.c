#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*Consideremos un arquivo tipo AUT_jobs_2007_2016.dat (creado no boletín anterior) que contén
información de empregos en formato binario. Escribide un programa cunha función que lea todos os
datos dese arquivo binario entre dúas datas concretas pasadas como argumentos, os garde nunha
estrutura DatosEmpregos_d, e devolva o punteiro a esa estrutura. Facede reserva dinámica de
memoria para os vectores onde se almacenan as series de datos (tamaño axustado ao número de
entradas entre as datas indicadas). Imprimide os datos almacenados na estrutura dende a función
main(), e finalmente liberade a memoria.
Tede en conta que DatosEmpregos_d é unha estrutura que almacena o mesmo tipo de información que DatosEmpregos,
pero que ten campos que son punteiros (para os que hai que facer reserva dinámica de memoria explícita) en vez de
vectores. Precisades manexar os dous tipos de estruturas para facer este exercicio xa que AUT_jobs_2007_2016.dat foi
creado a partir da estrutura DatosEmpregos, e a nova función ten que devolver un punteiro a unha estrutura
DatosEmpregos_d.*/

typedef struct {
    char code[22];
    char pais [22];
    float año[10];
}Seriex;
typedef struct{
    Seriex series[10];
    int ano_inicio;
    int ano_fin;
    char pais[22];
    char cod[22];
}DatosEmpregos;
typedef struct {
    char pais;
    int ano_inicio;
    int ano_fin;
    Seriex series [2];
}DatosEmpregos_d;
DatosEmpregos_d transforma(DatosEmpregos datos, int ano_inicial, int ano_final) {
    DatosEmpregos_d d;
    d.pais = datos.pais;
    d.ano_inicio = datos.ano_inicio;
    d.ano_fin = datos.ano_fin;
    d.series = (Seriex*)malloc(sizeof(Seriex) * 10);
    for (int i = 0; i < 10; i++) {
        Seriex s = d.series[i];

        int tamanho = ano_final - ano_inicial + 1;
        s.año = (float*)malloc(sizeof(float) * (tamanho));

        int indice_datos_originales = ano_inicial - 2007;
        for (int k = 0; k < tamanho; k++) {
            s.año[k] = datos.series[i].año[indice_datos_originales + k];
        }

        // [ 2007, 2008, 2009, 2010, 2011, 2012 ]
        // [ 4   , 5,    6,    3,    8,    9    ]

        // 2008 - 2010 => 5, 6, 3
        // tamanho = 3
        // indice_datos_originales = 1
    }

    return d;
}

