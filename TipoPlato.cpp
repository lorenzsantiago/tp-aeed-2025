#include "TipoPlato.h"
#include <string>
#include <iostream>
using namespace std;
const int CANTIDAD_TIPOS = 5;
struct TipoPlato {
	int id;
	string nombre;
	string descripcion;
};

TipoPlato tipos[] = {{1, "Entrada", "Platos livianos para abrir el apetito"}, {2, "Principal", "Platos fuertes que constituyen la comida principal"} , {3, "Postre", "Platos dulces que se sirven al final"}, {4, "Bebida", "Líquidos para acompañar las comidas"}, {5, "Guarnición", "Acompañamientos del plato principal"}};

/****************************************************
* Función: [mostrarTiposDePlato]
* Parámetros: no recibe
* Retorna:
* - [void]
* Descripción:
* [Muestra los tipos de platos que existen]
****************************************************/
void mostrarTiposDePlato() {
	cout << "Listado de Tipos de Plato:\n";
	for (int i = 0; i < CANTIDAD_TIPOS; i++) {
		cout <<tipos[i].id<< "- " << tipos[i].nombre << ": " << tipos[i].descripcion << endl;
	}
	cout << endl;
}

/****************************************************
* Función: [validarTipoPlato]
* Parámetros:
* - [int id] : [identificador de una receta]
* Retorna:
* - [bool] : [si el id es valido]
* Descripción:
* [Valida si el tipo de plato seleccionado existe]
****************************************************/
bool validarTipoPlato(int id) {
    return id >= 1 && id <= CANTIDAD_TIPOS;
}

/****************************************************
* Función: [nombreTipoPlato]
* Parámetros:
* - [int id] : [indetificador de una receta]
* Retorna:
* - [string] : [el nombre del tipo de plato correspondiente al id]
* Descripción:
* [Muestra por pantalla el nombre del tipo de plato del id seleccionado]
****************************************************/
string nombreTipoPlato(int id) {
    if (!validarTipoPlato(id)) return "Tipo invalido";
    return tipos[id - 1].nombre;
}
