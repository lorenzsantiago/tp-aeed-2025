#include <string>
#include <iostream>
#include "RegionOrigen.h"
using namespace std;
const int CANTIDAD_REGIONES = 5;

struct RegionOrigen {
	int id;
	string nombre;
	string caracteristicaPrincipal;
};
RegionOrigen regiones[] = 
{{1,"Italiana", {"Pizza, Pasta Carbonara, Risotto, Lasagna"}}, 
{2, "Rumana", {"Sarmale, Ciorba, Mamaliga, Cozonac"}},
{3, "Japonesa", {"Sushi, Ramen, Okonomiyaki, Tempura"}},
{4, "Argentina", {"Asado, Empanadas, Locro, Milanesa"}},
{5, "Mexicana", {"Tacos, Enchiladas, Guacamole, Mole"}}};

/****************************************************
* Función: [mostrarRegiones]
* Parámetros: no recibe
* Retorna:
* - [void]
* Descripción:
* [Muestra por pantalla las regiones de origen existentes]
****************************************************/
void mostrarRegiones() {
	cout << "Listado de Regiones de Origen:\n";
	for (int i = 0; i < CANTIDAD_REGIONES; i++) {
		cout<< regiones[i].id << "- " << regiones[i].nombre << ": " << regiones[i].caracteristicaPrincipal << endl;
	}
	cout << endl;
}

/****************************************************
* Función: [validarRegion]
* Parámetros:
* - [int id] : [identificador de una receta]
* Retorna:
* - [bool] : [si el id es valido]
* Descripción:
* [Valida si el tipo de plato seleccionado existe]
****************************************************/
bool validarRegion(int id) {
    return id >= 1 && id <= CANTIDAD_REGIONES;
}

/****************************************************
* Función: [nombreRegion]
* Parámetros:
* - [int id] : [identificador de una receta]
* Retorna:
* - [string] : [el nombre de la region de origen del plato correspondiente al id]
* Descripción:
* [Muestra por pantalla el nombre de la region de origen del id seleccionado]
****************************************************/
string nombreRegion(int id) {
    if (!validarRegion(id)) return "Region invalida";
    return regiones[id - 1].nombre;
}
