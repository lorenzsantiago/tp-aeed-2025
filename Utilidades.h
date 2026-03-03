#ifndef UTILIDADES_H
#define UTILIDADES_H

#include "Recetario.h"

void mostrarPaso(const Paso &p);

void mostrarReceta(const Receta& r);

void mostrarListaPasos(const ListaDePasos& lista);

void mostrarListaIngredientes(const ListaDeIngredientes& lista);

void mostrarIngrediente(const Ingrediente& ing);

void mostrarLegajoRecetario(const Recetario &rec);

void inicializarRecetario(RecetarioLista &recetario, int legajo);

void mostrarInfoRecetario(const RecetarioLista &recetario);

void insertarReceta(RecetarioLista &lista, const Receta &r);

void mostrarRecetario(const RecetarioLista &lista);

void liberarLista(RecetarioLista &lista);
#endif
