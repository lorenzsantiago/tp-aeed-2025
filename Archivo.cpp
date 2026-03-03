#include "Archivo.h"
#include <fstream>
#include <cstring>
#include <iostream>
#include <ctime>  
using namespace std;


struct IngredienteArch {
	char nombre[50];
	float cantidad;
	char unidad[20];
};

struct ListaDeIngredientesArch {
	IngredienteArch ingredientes[20];
	int cantIngredientes;
};

struct PasoArch {
	int numero;
	char descripcion[200];
};

struct ListaDePasosArch {
	PasoArch pasos[20];
	int cantPasos;
};

struct RecetaArch {
	char nombre[50];
	int tipoPlato;
	ListaDeIngredientesArch ingredientes;
	ListaDePasosArch pasos;
	bool tradicionFamiliar;
	int regionOrigen;
	int compartidoCon[10];
	int tlCompartidoCon;
};

struct RecetarioArch {
	RecetaArch recetario[50];
	int cantRecetas;
	tm fechaCreacion;   
	int legajo;
};


RecetarioArch convertirAArchivo(const RecetarioLista r) {
	RecetarioArch ra;
	ra.cantRecetas = r.cantRecetas;
	ra.legajo = r.legajo;
	ra.fechaCreacion = r.fechaCreacion;
	
	NodoReceta* actual = r.inicio;
	int i = 0;
	while (actual != nullptr && i < 50) {
		const NodoReceta rec = *actual;
		RecetaArch& recArch = ra.recetario[i];
		
		strcpy(recArch.nombre, rec.receta.nombre.c_str());
		recArch.tipoPlato = rec.receta.tipoPlato;
		recArch.tradicionFamiliar = rec.receta.tradicionFamiliar;
		recArch.regionOrigen = rec.receta.regionOrigen;
		recArch.tlCompartidoCon = rec.receta.tlCompartidoCon;
		
		for (int j = 0; j < rec.receta.tlCompartidoCon; j++)
			recArch.compartidoCon[j] = rec.receta.compartidoCon[j];
		
		recArch.ingredientes.cantIngredientes = rec.receta.ingredientes.cantIngredientes;
		for (int j = 0; j < rec.receta.ingredientes.cantIngredientes; j++) {
			strcpy(recArch.ingredientes.ingredientes[j].nombre,
				   rec.receta.ingredientes.ingredientes[j].nombre.c_str());
			recArch.ingredientes.ingredientes[j].cantidad = rec.receta.ingredientes.ingredientes[j].cantidad;
			strcpy(recArch.ingredientes.ingredientes[j].unidad,
				   rec.receta.ingredientes.ingredientes[j].unidad.c_str());
		}
		
		recArch.pasos.cantPasos = rec.receta.pasos.cantPasos;
		for (int j = 0; j < rec.receta.pasos.cantPasos; j++) {
			recArch.pasos.pasos[j].numero = rec.receta.pasos.pasos[j].numero;
			strcpy(recArch.pasos.pasos[j].descripcion,
				   rec.receta.pasos.pasos[j].descripcion.c_str());
		}
		
		actual = actual->siguiente;
		i++;
	}
	return ra;
}

RecetarioLista convertirDesdeArchivo(const RecetarioArch ra) {
	RecetarioLista r;
	r.cantRecetas = ra.cantRecetas;
	r.legajo = ra.legajo;
	r.fechaCreacion = ra.fechaCreacion;
	r.inicio = nullptr;
	
	NodoReceta* ultimo = nullptr; 
	
	for (int i = 0; i < ra.cantRecetas; i++) {
		const RecetaArch& recArch = ra.recetario[i];
		
		NodoReceta* nuevo = new NodoReceta;
		nuevo->siguiente = nullptr;
		
		nuevo->receta.nombre = recArch.nombre;
		nuevo->receta.tipoPlato = recArch.tipoPlato;
		nuevo->receta.tradicionFamiliar = recArch.tradicionFamiliar;
		nuevo->receta.regionOrigen = recArch.regionOrigen;
		nuevo->receta.tlCompartidoCon = recArch.tlCompartidoCon;
		
		for (int j = 0; j < recArch.tlCompartidoCon; j++)
			nuevo->receta.compartidoCon[j] = recArch.compartidoCon[j];
		
		nuevo->receta.ingredientes.cantIngredientes = recArch.ingredientes.cantIngredientes;
		for (int j = 0; j < recArch.ingredientes.cantIngredientes; j++) {
			nuevo->receta.ingredientes.ingredientes[j].nombre = recArch.ingredientes.ingredientes[j].nombre;
			nuevo->receta.ingredientes.ingredientes[j].cantidad = recArch.ingredientes.ingredientes[j].cantidad;
			nuevo->receta.ingredientes.ingredientes[j].unidad = recArch.ingredientes.ingredientes[j].unidad;
		}
		
		nuevo->receta.pasos.cantPasos = recArch.pasos.cantPasos;
		for (int j = 0; j < recArch.pasos.cantPasos; j++) {
			nuevo->receta.pasos.pasos[j].numero = recArch.pasos.pasos[j].numero;
			nuevo->receta.pasos.pasos[j].descripcion = recArch.pasos.pasos[j].descripcion;
		}
		
		if (r.inicio == nullptr)
			r.inicio = nuevo;
		else
			ultimo->siguiente = nuevo;
		
		ultimo = nuevo;
	}
	
	return r;
}

/****************************************************
* Función: guardarRecetarioBinario
* Parámetros:
* - const RecetarioLista &lista : recetario a guardar
* - const char* nombreArchivo: nombre del archivo binario
* Retorna:
* - void
* Descripción:
* Guarda todas las recetas del recetario en un archivo
* binario, recorriendo la lista enlazada y escribiendo
* cada receta en binario.
****************************************************/
void guardarRecetarioBinario(const RecetarioLista& recetario, const char* nombreArchivo) {

    // Convierte la lista a estructura de archivo
    RecetarioArch ra = convertirAArchivo(recetario);

    // Abre archivo en modo binario escritura
    ofstream archivo(nombreArchivo, ios::binary);

    if (!archivo) {
        cout << "Error al abrir el archivo para escritura.\n";
        return;
    }

    // Escribe todo el struct de una 
    archivo.write(reinterpret_cast<char*>(&ra), sizeof(RecetarioArch));

    // Cierra archivo
    archivo.close();
}



/****************************************************
* Función: leerRecetarioBinario
* Parámetros:
* - const char* nombreArchivo : nombre del archivo binario
* Retorna:
* - RecetarioLista : recetario cargado desde el archivo
* Descripción:
* Abre un archivo binario, lee las recetas almacenadas
* y reconstruye el recetario utilizando una lista enlazada.
****************************************************/
RecetarioLista leerRecetarioBinario(const char* nombreArchivo) {

    RecetarioArch ra;
    RecetarioLista lista;

    // Inicializa lista vacía
    lista.inicio = nullptr;
    lista.cantRecetas = 0;

    // Abre archivo en modo binario lectura
    ifstream archivo(nombreArchivo, ios::binary);

    if (!archivo) {
        cout << "Error al abrir el archivo para lectura.\n";
        return lista;
    }

    // Lee todo el struct
    archivo.read(reinterpret_cast<char*>(&ra), sizeof(RecetarioArch));

    archivo.close();

    // Convierte a lista enlazada
    lista = convertirDesdeArchivo(ra);

    return lista;
}

