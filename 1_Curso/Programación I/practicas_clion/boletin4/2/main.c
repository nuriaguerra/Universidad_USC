#include <stdio.h>
#include <stdbool.h>

int main(void) {
    int sum=0,dia,mes,ano,fecha[3];
    bool bisiesto;
    int dias_mes[13];
    dias_mes[1]=31;
    dias_mes[2]=28;
    dias_mes[3]=31;
    dias_mes[4]=30;
    dias_mes[5]=31;
    dias_mes[6]=30;
    dias_mes[7]=31;
    dias_mes[8]=31;
    dias_mes[9]=30;
    dias_mes[10]=31;
    dias_mes[11]=30;
    dias_mes[12]=31;

    printf("Dia (dd): \n");
    scanf("%d",&dia);
    fecha[0] = dia;
    printf("Mes (mm): \n");
    scanf("%d",&mes);
    fecha[1] = mes;
    printf("Ano (aa): \n");
    scanf("%d",&ano);
    fecha[2] = ano;
    printf("Fecha: %d/%d/%d\n", fecha[0],fecha[1],fecha[2]);
    if (ano%4==0) {
        bisiesto = false;
    }


    for (int i=1;i<=mes;i++) {
        if (i<mes) {
            sum += dias_mes[i];
            printf("Sumando mes %d\n", i);
        }
        if (i==mes) {
            sum += dia;
            printf("Sumando %d del mes %d\n",dia,i);
        }

    }
    if (mes>2 && bisiesto==true) {
        sum += 1;
        printf("Sumando 29 de febrero...");
    }
    printf("Fecha = %d/%d\n",sum,365+bisiesto);
    return 0;
}
