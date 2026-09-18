#ifndef SOLICITUDES_H
#define SOLICITUDES_H

#include "cola-1.h"
#include "lista-1.h"

void recibirSolicitudes (TCOLA *q, TLISTA l);
void consultarSolicitudes(TCOLA q);
void venderEntradas(TCOLA *q);

#endif