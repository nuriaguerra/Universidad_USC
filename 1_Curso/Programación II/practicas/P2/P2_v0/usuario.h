#ifndef USUARIOS_H
#define USUARIOS_H

#include "lista-1.h"

int verificarEmail (TLISTA l, const char *email);
int validarEmail(const char *email);
void darAltaUsuario (TLISTA *l);
void darBaixaUsuario (TLISTA *l);
void _strip_line(char *buffer);
void lerUsuariosFicheiro(TLISTA *l, const char *nomeFichero);
void gardarUsuariosFicheiro(TLISTA l, const char *nomeFichero);

#endif