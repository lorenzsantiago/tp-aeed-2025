#include "Recetario.h"
#include "Utilidades.h"
#include "TipoPlato.h"
#include "RegionOrigen.h"
#include <iostream>
#include <string>
#include <ctime>
using namespace std;

/****************************************************
* Función: [mostrarPaso]
* Parámetros:
* - [const Paso& p] : [el paso de una receta]
* Retorna:
* - [void]
* Descripción:
* [Muestra por pantalla el paso de una receta]
****************************************************/
void mostrarPaso(const Paso &p) {
    cout << p.numero << "-. " << p.descripcion << endl;
}



/****************************************************
* Función: [mostrarReceta]
* Parámetros:
* - [const Receta& r] : [una receta]
* Retorna:
* - [void]
* Descripción:
* [Muestra por pantalla la informacion de una receta]
****************************************************/
void mostrarReceta(const Receta &r) {
    cout << "*.Receta: " << r.nombre << endl;
    cout << "*.Tipo de plato: " << nombreTipoPlato(r.tipoPlato) << endl;
    cout << "*.Region de origen: " << nombreRegion(r.regionOrigen) << endl;
    cout << "*.Tradicion familiar: " << (r.tradicionFamiliar ? "Si" : "No") << endl;
	cout << "*.Compartido con " << r.tlCompartidoCon << " personas:" << endl;
	for(int i=0; i <r.tlCompartidoCon; i++){
		cout << "    -" << i+1 << ". " << r.compartidoCon[i] << endl;
	}

    mostrarListaIngredientes(r.ingredientes);
    mostrarListaPasos(r.pasos);
}



/****************************************************
* Función: [mostrarListaPasos]
* Parámetros:
* - [const ListaDePasos& lista] : [la lista de pasos de una receta]
* Retorna:
* - [void]
* Descripción:
* [Muestra por pantalla la lista de pasos de una receta]
****************************************************/
void mostrarListaPasos(const ListaDePasos &lista) {
    cout << "========== Pasos de la receta ==========" << endl;
    for (int i = 0; i < lista.cantPasos; i++) {
        mostrarPaso(lista.pasos[i]);
    }
}



/****************************************************
* Función: [mostrarListaIngredientes]
* Parámetros:
* - [const ListaDeIngredientes& lista] : [la lista de ingredientes de una receta]
* Retorna:
* - [void]
* Descripción:
* [Muestra por pantalla la lista de ingredientes de una receta]
****************************************************/
void mostrarListaIngredientes(const ListaDeIngredientes &lista) {
    cout << "=========== Ingredientes ==========" << endl;
    for (int i = 0; i < lista.cantIngredientes; i++) {
        mostrarIngrediente(lista.ingredientes[i]);
    }
}



/****************************************************
* Función: [mostrarIngrediente]
* Parámetros:
* - [const Ingrediente& ing] : [un ingrediente]
* Retorna:
* - [void] :
* Descripción:
* [Muestra por pantalla el ingrediente de una receta]
****************************************************/
void mostrarIngrediente(const Ingrediente &ing) {
    cout << "-. " << ing.nombre << ": " << ing.cantidad << " " << ing.unidad << endl;
}



/****************************************************
* Función: [mostrarRecetario]
* Parámetros:
* - [const Recetario& rec] : [un recetario(es const y se pasa por parametros porque solo se usa para mostrar)]
* Retorna:
* - [void]
* Descripción:
* [Muestra por pantalla el legajo del usuario al que pertenece el recetario]
****************************************************/
void mostrarLegajoRecetario(const Recetario &rec) {
    cout << "============== Recetario del usuario " << rec.legajo << " ==============" << endl;
}



/****************************************************
* Función: [inicializarRecetario]
* Parámetros:
* - [RecetarioLista &recetario] : [un recetario]
* - [int legajo] : [legajo del usuario del recetario]
* Retorna:
* - [void]
* Descripción:
* [Inicializa la hora en la que fue abierto el recetario]
****************************************************/
void inicializarRecetario(RecetarioLista &recetario, int legajo) {
    time_t ahora;
    tm* fechaActual;

    time(&ahora);
    fechaActual = localtime(&ahora);

    recetario.fechaCreacion = *fechaActual;
    recetario.legajo = legajo;
    recetario.cantRecetas = 0;
    recetario.inicio = nullptr;
}


/****************************************************
* Función: [insertarReceta]
* Parámetros:
* - [RecetarioLista &lista] : [una lista de recetas(recetario)]
* - [const Receta &r] : [una receta]
* Retorna:
* - [void]
* Descripción:
* [Agrega la receta a la lista de recetas]
****************************************************/
void insertarReceta(RecetarioLista &lista, const Receta &r) {
    NodoReceta* nuevo = new NodoReceta;
    nuevo->receta = r;
    nuevo->siguiente = nullptr;

    if (lista.inicio == nullptr) {
        lista.inicio = nuevo;
    } else {
        NodoReceta* actual = lista.inicio;
        while (actual->siguiente != nullptr) {
            actual = actual->siguiente;
        }
        actual->siguiente = nuevo;
    }

    lista.cantRecetas++;
}


void mostrarRecetario(const RecetarioLista &lista) {
    NodoReceta* actual = lista.inicio;
    int nro = 1;

    while (actual != nullptr) {
        cout << "Receta Nro. " << nro << endl;
        mostrarReceta(actual->receta);
        cout << "------------------------\n";
        actual = actual->siguiente;
        nro++;
    }
}




/****************************************************
* Función: liberarLista
* Parámetros:
* - RecetarioLista &lista : lista de recetas a liberar
* Retorna:
* - void
* Descripción:
* Libera toda la memoria dinámica utilizada por la
* lista enlazada de recetas, eliminando nodo por nodo
* y dejando la lista vacía.
****************************************************/
void liberarLista(RecetarioLista &lista) {
    NodoReceta *aux;
    while (lista.inicio != nullptr) {
        aux = lista.inicio;
        lista.inicio = lista.inicio->siguiente;
        delete aux;
    }
    lista.cantRecetas = 0;
}

