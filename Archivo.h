#ifndef ARCHIVO_H
#define ARCHIVO_H

#include <string>
#include "Recetario.h"   

void guardarRecetarioBinario(const RecetarioLista& recetario, const char* nombreArchivo);
RecetarioLista leerRecetarioBinario(const char* nombreArchivo);

#endif
