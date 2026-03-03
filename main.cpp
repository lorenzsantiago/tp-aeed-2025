#include "Recetario.h"
#include "Utilidades.h"
#include "TipoPlato.h"
#include "RegionOrigen.h"
#include "Archivo.h"
#include <iostream>
#include <windows.h>
#include <string>
using namespace std;

// ===================== FUNCIONES AUXILIARES =====================

/****************************************************
* Función: esPrimo
* Parámetros:
* - int numero : número a evaluar
* Retorna:
* - bool : true si el número es primo, false si no lo es
* Descripción:
* Determina si un número entero es primo verificando
* la cantidad de divisores que posee.
****************************************************/
bool esPrimo(int n) {
	if (n <= 1) return false;
	for (int i = 2; i * i <= n; ++i) {
		if (n % i == 0) return false;
	}
	return true;
}


/****************************************************
* Función: calcularContrasena
* Parámetros:
* - int numero : número base para el cálculo
* Retorna:
* - int : contraseña calculada
* Descripción:
* Calcula una contraseña a partir de un número
* utilizando operaciones matemáticas y validaciones
* específicas definidas por el sistema.
****************************************************/
int calcularContrasena(int legajo) {
	int dig1 = (legajo / 10000) % 10;
	int dig3 = (legajo / 100) % 10;
	int dig5 = legajo % 10;
	
	int N = dig1 * 100 + dig3 * 10 + dig5;
	
	int anio = 2025;
	int ultimosDos = anio % 100;
	int sumaPrimos = 0;
	for (int i = 2; i < ultimosDos; ++i) {
		if (esPrimo(i)) sumaPrimos += i;
	}
	
	int ultimosTres = legajo % 1000;
	return (N + sumaPrimos) * 1000 + ultimosTres;
}


/****************************************************
* Función: presionarEnter
* Parámetros:
* - Ninguno
* Retorna:
* - void
* Descripción:
* Pausa la ejecución del programa hasta que el
* usuario presione ENTER.
****************************************************/
void presionarEnter() {
	cout << "\nPresione ENTER para continuar...";
	cin.ignore(); // Para limpiare el ENTER anterior si hubo uno en algún cin anterior
	cin.get(); // Espera que el usuario toque ENTER 
}


/****************************************************
* Función: presionarEnterInicio
* Parámetros:
* - Ninguno
* Retorna:
* - void
* Descripción:
* Pausa la ejecución del programa al inicio,
* solicitando al usuario que presione ENTER
* para continuar.
****************************************************/
void presionarEnterInicio() {
    cout << "\nPresione ENTER para continuar...";
	char c;
	// Mientras el caracter no sea ENTER (\n), el bucle sigue
    while ((c = cin.get()) != '\n' && c != EOF){}
}


/****************************************************
* Función: limpiarPantalla
* Parámetros:
* - Ninguno
* Retorna:
* - void
* Descripción:
* Limpia la pantalla de la consola para mejorar
* la visualización de los menús y mensajes.
****************************************************/
void limpiarPantalla() {
	system("cls");
}


// ===================== PANTALLA DE BIENVENIDA =====================

/****************************************************
* Función: pantallaBienvenida
* Parámetros:
* - Ninguno
* Retorna:
* - void
* Descripción:
* Muestra por pantalla un mensaje de bienvenida
* al sistema de recetario familiar.
****************************************************/
void pantallaBienvenida() {
	limpiarPantalla();
	cout << "==========================================================================================================" << endl;
	cout << "             ####     #                                   #      #                    ##                  " << endl;
	cout << "             #   #                                               #                     #                  " << endl;
	cout << "             ####    ##    ##   ###   #  #   ##   ###    ##    ###   ##         ###    #                  " << endl;
	cout << "             #   #    #   # ##  #  #  #  #  # ##  #  #    #   #  #  #  #       #  #    #                  " << endl;
	cout << "             #   #    #   ##    #  #   ##   ##    #  #    #   #  #  #  #       #  #    #                  " << endl;
	cout << "             ####    ###   ###  #  #   ##    ###  #  #   ###   ###   ##         ####  ###                 " << endl;

	cout << endl;
	cout << endl;
	
	cout << "                         #                                                                               # " << endl;
	cout << " ###                     #                 #             ####                #   ##    #                 # " << endl;
	cout << " #  #                   ###                              #                        #                      # " << endl;
	cout << " #  #   ##    ###   ##   #     ###  # #   ##    ##       ###   ###   ## #   ##    #   ##    ###   # #    # " << endl;
	cout << " ###   # ##  #     # ##  # #  #  #  ## #   #   #  #      #    #  #   # # #   #    #    #   #  #   ## #   # " << endl;
	cout << " #  #  ##    #     ##    # #  #  #  #      #   #  #      #    #  #   # # #   #    #    #   #  #   #       " << endl;
	cout << " #  #   ###   ###   ###   #    #### #     ###   ##       #     ####  #   #  ###  ###  ###   ####  #      # " << endl;
	cout << "==========================================================================================================" << endl;
	
	cout << endl;
	
	presionarEnterInicio();
	limpiarPantalla();
}


// ===================== LOGIN =====================
int legajo;
/****************************************************
* Función: login
* Parámetros:
* - Ninguno
* Retorna:
* - bool : true si el login es correcto, false en caso contrario
* Descripción:
* Solicita al usuario las credenciales de acceso y
* valida la contraseña ingresada para permitir o no
* el acceso al sistema.
****************************************************/
bool login() {
	int inputPass;
	int intentos = 0;
	
	while (intentos < 3) {
		limpiarPantalla();
		cout << "\nIngrese su numero de legajo (5 dígitos): ";
		
		if (!(cin >> legajo)) {
			cin.clear();
			while (cin.get() != '\n');
			cout << "\nUsted no ingreso un numero valido.\n";
			intentos++;
			presionarEnterInicio();
			continue;
		}
		
		if (legajo < 10000 || legajo > 99999) {
			cout << "\nLegajo invalido. Debe tener 5 digitos.\n";
			intentos++;
			presionarEnter();
			continue;
		}
		
		int contrasenaCorrecta = calcularContrasena(legajo);
		
		cout << "Ingrese su contraseña (número): ";
		
		if (!(cin >> inputPass)) {
			cin.clear();
			while (cin.get() != '\n');
			cout << "\nUsted no ingreso un numero valido.\n";
			intentos++;
			presionarEnterInicio();
			continue;
		}
		
		if (inputPass == contrasenaCorrecta) {
			cout << "\nLogin exitoso.\n";
			presionarEnter();
			limpiarPantalla();
			return true;
		} else {
			cout << "\nContraseña incorrecta.\n";
			intentos++;
			presionarEnter();
		}
	}
	
	cout << "\nHa superado el número de intentos permitidos. Cerrando la aplicacion.\n";
	// Hace una pausa para que se llegue a leer
	Sleep(3000);
	return false;
}


/****************************************************
* Función: [cargarReceta]
* Parámetros:
* - [RecetarioLista& recetario] : [recetario general donde se almacenan las recetas]
* - [bool esTradicionFamiliar] : [indica si la receta es de tradición familiar]
* Retorna:
* - [void]
* Descripción:
* [Carga una receta solicitando los datos al usuario y la inserta en la lista enlazada del recetario.]
****************************************************/
void cargarReceta(RecetarioLista &recetario, bool esTradicionFamiliar) {

    if (recetario.cantRecetas >= 50) {
        cout << "No se pueden cargar mas recetas.\n";
        presionarEnter();
        return;
    }

    Receta r; //receta temporal

    //TIPO DE PLATO
    int tipo;
    cout << "=============== MI RECETA Nro." << recetario.cantRecetas + 1 << " ===============" << endl;
    cout << " " << endl;
    do {
        mostrarTiposDePlato();
        cout << "Seleccione el tipo de plato: ";
        cin >> tipo;
        if (!validarTipoPlato(tipo)) {
            cout << "Tipo invalido, reingrese.\n";
            presionarEnter();
        }
    } while (!validarTipoPlato(tipo));
    r.tipoPlato = tipo;

    limpiarPantalla();

    //NOMBRE 
    cout << "=============== MI RECETA Nro." << recetario.cantRecetas + 1 << " ===============" << endl;
    cout << "Nombre de la receta: ";
    cin.ignore();
    getline(cin, r.nombre);

    limpiarPantalla();

    //INGREDIENTES
    cout << "=============== MI RECETA Nro." << recetario.cantRecetas + 1 << " ===============" << endl;
    cout << "Ingrese la cantidad de ingredientes de la receta: ";
    cin >> r.ingredientes.cantIngredientes;

    while (r.ingredientes.cantIngredientes > 20 || r.ingredientes.cantIngredientes <= 0) {
        cout << "Cantidad inválida. Ingrese un número entre 1 y 20: ";
        cin >> r.ingredientes.cantIngredientes;
    }

    cin.ignore();
    for (int l = 0; l < r.ingredientes.cantIngredientes; l++) {
        cout << "Ingrediente " << l + 1 << ":\n";
        cout << "* Nombre: ";
        getline(cin, r.ingredientes.ingredientes[l].nombre);

        cout << "* Cantidad: ";
        cin >> r.ingredientes.ingredientes[l].cantidad;

        cout << "* Unidad (ej: gramos, ml, cucharadas): ";
        cin.ignore();
        getline(cin, r.ingredientes.ingredientes[l].unidad);
    }

    limpiarPantalla();

    //PASOS
    cout << "=============== MI RECETA Nro." << recetario.cantRecetas + 1 << " ===============" << endl;
    cout << "Ingrese la cantidad de pasos de la receta: ";
    cin >> r.pasos.cantPasos;

    while (r.pasos.cantPasos > 20 || r.pasos.cantPasos <= 0) {
        cout << "Cantidad invalida. Ingrese un número entre 1 y 20: ";
        cin >> r.pasos.cantPasos;
    }

    cin.ignore();
    for (int l = 0; l < r.pasos.cantPasos; l++) {
        r.pasos.pasos[l].numero = l + 1;
        cout << "\nPaso " << l + 1 << ":\n";
        cout << "Descripción: ";
        getline(cin, r.pasos.pasos[l].descripcion);
    }

    limpiarPantalla();

    //TRADICIÓN
    r.tradicionFamiliar = esTradicionFamiliar;

    //REGIÓN
    int region;
    cout << "=============== MI RECETA Nro." << recetario.cantRecetas + 1 << " ===============" << endl;
    do {
        mostrarRegiones();
        cout << "Seleccione la region origen de la receta: ";
        cin >> region;
        if (!validarRegion(region)) {
            cout << "Region invalida, reingrese.\n";
            presionarEnter();
        }
    } while (!validarRegion(region));
    r.regionOrigen = region;

    limpiarPantalla();

    //COMPARTIDOS
    cout << "=============== MI RECETA Nro." << recetario.cantRecetas + 1 << " ===============" << endl;
    cout << "\n¿Con cuantas personas compartio la receta? ";
    cin >> r.tlCompartidoCon;

    while (r.tlCompartidoCon > 10 || r.tlCompartidoCon < 0) {
        cout << "Cantidad invalida. Ingrese un número entre 0 y 10: ";
        cin >> r.tlCompartidoCon;
    }

    for (int l = 0; l < r.tlCompartidoCon; l++) {
        cout << "Ingrese el legajo de la persona " << l + 1 << " (5 digitos): ";
        cin >> r.compartidoCon[l];
    }

    limpiarPantalla();

    //INSERCIÓN EN LA LISTA
    insertarReceta(recetario, r);
}





// ===================== SUBMENUS =====================
char nombreArchivoActual[50] = "";
bool archivoYaCargado = false;
// -------- Submenu Cargar Recetas --------
/****************************************************
* Función: submenuCargarRecetas
* Parámetros:
* - RecetarioLista& recetario : recetario general administrado como lista
* Retorna:
* - void
* Descripción:
* Muestra el submenú de carga de recetas y permite cargar recetas
  individuales o de tradición familiar, además de visualizar tipos
  de platos y regiones de origen.
****************************************************/
void submenuCargarRecetas(RecetarioLista &recetario) {

    char opcion;
    do {
        limpiarPantalla();
        cout << "\nMenú Carga de Recetas\n";
        cout << "==========================\n";
        cout << "1.- Ver Tipos de Platos\n";
        cout << "2.- Ver Regiones de Origen\n";
        cout << "3.- Cargar Receta Individual\n";
        cout << "4.- Cargar Receta de Tradicion Familiar\n";
        cout << "5.- Cargar Recetario desde Archivo\n";
        cout << "X.- Volver al menú principal\n";
        cout << "Ingrese una opcion: ";
        cin >> opcion;
		
        opcion = toupper(opcion);
		
        switch (opcion) {
        case '1':
            limpiarPantalla();
            mostrarTiposDePlato();
            presionarEnter();
            break;
			
        case '2':
            limpiarPantalla();
            mostrarRegiones();
            presionarEnter();
            break;
			
        case '3': { // Cargar receta individual
            char respuesta;
            do {
                limpiarPantalla();
                cargarReceta(recetario, false);
				
                while (true) {
                    limpiarPantalla();
                    cout << "=============== FIN ===============" << endl;
                    cout << "\nDesea cargar otra receta? (S/N): ";
                    cin >> respuesta;
                    respuesta = toupper(respuesta);
					
                    if (respuesta == 'S' || respuesta == 'N')
                        break;
					
                    cout << "Opcion invalida. Ingrese S o N.\n";
                    presionarEnter();
                }
            } while (respuesta == 'S');
            break;
        }
        case '4': { // Cargar receta de tradición familiar
            char respuesta;
            do {
                limpiarPantalla();
                cargarReceta(recetario, true);
				
                while (true) {
                    limpiarPantalla();
                    cout << "=============== FIN ===============" << endl;
                    cout << "\nDesea cargar otra receta? (S/N): ";
                    cin >> respuesta;
                    respuesta = toupper(respuesta);
					
                    if (respuesta == 'S' || respuesta == 'N')
                        break;
					
                    cout << "Opcion invalida. Ingrese S o N.\n";
                    presionarEnter();
                }
            } while (respuesta == 'S');
            break;
        }
        case '5': {
			if (archivoYaCargado) {
				cout << "El archivo ya fue cargado anteriormente.\n";
				presionarEnter();
				break;
			}
			
			if (recetario.cantRecetas > 0) {
				cout << "No se puede cargar un archivo si ya hay recetas en memoria.\n";
				presionarEnter();
				break;
			}
			
			limpiarPantalla();
			
			char nombre[50];
			cout << "Ingrese el nombre del archivo (.bin): ";
			cin >> nombre;
			strcat(nombre, ".bin");
			
			RecetarioLista recetarioArchivo = leerRecetarioBinario(nombre);
			
			if (recetarioArchivo.inicio == nullptr) {
				cout << "No se pudo cargar el recetario desde el archivo.\n";
			} else {
				recetario = recetarioArchivo;
				strcpy(nombreArchivoActual, nombre);
				archivoYaCargado = true;
				
				cout << "Recetario cargado correctamente.\n";
				cout << "Legajo creador: " << recetario.legajo << endl;
				cout << "Fecha de creación: "
					 << recetario.fechaCreacion.tm_mday << "/"
					 << recetario.fechaCreacion.tm_mon + 1 << "/"
					 << recetario.fechaCreacion.tm_year + 1900 << endl;
			}
			
			presionarEnter();
			break;
		}
        }
    } while (opcion != 'X');

    limpiarPantalla();
}


// -------- Submenu Consultar Recetas --------
/****************************************************
* Función: submenuConsultarRecetas
* Parámetros:
* - RecetarioLista &lista : lista de recetas cargadas
* Retorna:
* - void
* Descripción:
* Muestra un menú de consultas que permite al usuario
* visualizar recetas filtradas por tipo de plato,
* región de origen o tradición familiar. La función
* recorre la lista de recetas, muestra únicamente las
* que cumplen el criterio seleccionado y permite al
* usuario elegir una para ver su información completa.
****************************************************/
void submenuConsultarRecetas(const RecetarioLista &lista){
	
	char opcion;
	do {
		limpiarPantalla();
		cout << "\nMenu de Consultas\n";
		cout << "==========================\n";
		cout << "1.- Recetas por Tipo de Plato\n";
		cout << "2.- Recetas por Regiones de Origen\n";
		cout << "3.- Recetas de Tradicion Familiar\n";
		cout << "X.- Volver al menú principal\n";
		cout << "Ingrese una opcion: ";
		cin >> opcion;
		opcion = toupper(opcion);
		
		limpiarPantalla();
		
		switch(opcion){
			case '1': { // RECETAS POR TIPO DE PLATO
				int tipo;
				do {
					mostrarTiposDePlato();
					cout << "Seleccione el Tipo de Plato: ";
					cin >> tipo;
				} while (!validarTipoPlato(tipo));
				
				limpiarPantalla();
				
				cout << "======= RECETAS de " << nombreTipoPlato(tipo) << " =======" << endl;
				
				NodoReceta *actual = lista.inicio;
				Receta *seleccionadas[50];
				int cant = 0;
				
				while (actual != NULL) {
					if (actual->receta.tipoPlato == tipo) {
						cout << (cant + 1) << ". " << actual->receta.nombre << endl;
						seleccionadas[cant] = &actual->receta;
						cant++;
					}
					actual = actual->siguiente;
				}
				
				if (cant == 0) {
					cout << "\nNo hay recetas en esta categoria.\n";
					presionarEnter();
					break;
				}
				
				int opcionReceta;
				cout << "\nSeleccione una receta (1-" << cant << "): ";
				cin >> opcionReceta;
				
				if (opcionReceta < 1 || opcionReceta > cant) {
					cout << "Opcion invalida.\n";
					presionarEnter();
					break;
				}
				
				limpiarPantalla();
				mostrarReceta(*seleccionadas[opcionReceta - 1]);
				presionarEnter();
				
				break;
			}
			case '2': { // RECETAS POR REGION DE ORIGEN
				
				int region;
				do {
					mostrarRegiones();
					cout << "Seleccione la Region de Origen: ";
					cin >> region;
				} while (!validarRegion(region));
				
				limpiarPantalla();
				
				cout << "======= RECETAS de comida " << nombreRegion(region) << " =======" << endl;
				
				NodoReceta *actual = lista.inicio;
				Receta *seleccionadas[50];
				int cant = 0;
				
				while (actual != NULL) {
					if (actual->receta.regionOrigen == region) {
						cout << (cant + 1) << ". " << actual->receta.nombre << endl;
						seleccionadas[cant] = &actual->receta;
						cant++;
					}
					actual = actual->siguiente;
				}
				
				if (cant == 0) {
					cout << "\nNo hay recetas en esta categoria.\n";
					presionarEnter();
					break;
				}
				
				int opcionReceta;
				cout << "\nSeleccione una receta (1-" << cant << "): ";
				cin >> opcionReceta;
				
				if (opcionReceta < 1 || opcionReceta > cant) {
					cout << "Opcion invalida.\n";
					presionarEnter();
					break;
				}
				
				limpiarPantalla();
				mostrarReceta(*seleccionadas[opcionReceta - 1]);
				presionarEnter();
				
				break;
			}
			case '3': { // RECETAS DE TRADICION FAMILIAR
				limpiarPantalla();
				cout << "======= RECETAS DE TRADICION FAMILIAR =======" << endl;
				
				NodoReceta *actual = lista.inicio;
				Receta *seleccionadas[50];
				int cant = 0;
				
				while (actual != NULL) {
					if (actual->receta.tradicionFamiliar) {
						cout << (cant + 1) << ". " << actual->receta.nombre << endl;
						seleccionadas[cant] = &actual->receta;
						cant++;
					}
					actual = actual->siguiente;
				}
				
				if (cant == 0) {
					cout << "\nNo hay recetas de tradicion familiar.\n";
					presionarEnter();
					break;
				}
				
				int opcionReceta;
				cout << "\nSeleccione una receta (1-" << cant << "): ";
				cin >> opcionReceta;
				
				if (opcionReceta < 1 || opcionReceta > cant) {
					cout << "Opcion invalida.\n";
					presionarEnter();
					break;
				}
				
				limpiarPantalla();
				mostrarReceta(*seleccionadas[opcionReceta - 1]);
				presionarEnter();
				
				break;
			}
		}
	}while (opcion != 'X');
		limpiarPantalla();
}



	
	// -------- Submenu Estadisticas Recetario --------
/****************************************************
* Función: submenuEstadisticas
* Parámetros:
* - const RecetarioLista &lista : lista de recetas cargadas
* Retorna:
* - void
* Descripción:
* Muestra un menú de estadísticas que analiza las recetas
* cargadas y permite conocer mas informacion sobre el recetario.
****************************************************/
void submenuEstadisticas(const RecetarioLista &lista) {
	char opcion;

	do {
		limpiarPantalla();
		cout << "\nMenu de Estadisticas\n";
		cout << "===============================\n";
		cout << "1.- Tipo de Plato mas frecuente\n";
		cout << "2.- Region de Origen con más recetas\n";
		cout << "3.- Legajo con mas recetas compartidas\n";
		cout << "4.- Recetas de Tradicion Familiar\n";
		cout << "X.- Volver al menu principal\n";
		cout << "Ingrese una opcion: ";
		cin >> opcion;
		opcion = toupper(opcion);
		
		limpiarPantalla();
		
		switch (opcion) {
		case '1': { // TIPO DE PLATO MAS FRECUENTE
			int contador[6] = {0};
			NodoReceta* actual = lista.inicio;
			
			while (actual != nullptr) {
				contador[actual->receta.tipoPlato]++;
				actual = actual->siguiente;
			}
			
			int max = 0, tipo = 0;
			for (int i = 1; i <= 5; i++) {
				if (contador[i] > max) {
					max = contador[i];
					tipo = i;
				}
			}
			
			if (max == 0)
				cout << "No hay recetas cargadas.\n";
			else
				cout << "El tipo de plato más frecuente es: "
				     << nombreTipoPlato(tipo)
				     << " (" << max << " recetas)\n";
			
			presionarEnter();
			break;
		}
		case '2': { //REGION CON MAS RECETAS
			int contador[6] = {0};
			NodoReceta* actual = lista.inicio;
			
			while (actual != nullptr) {
				contador[actual->receta.regionOrigen]++;
				actual = actual->siguiente;
			}
			
			int max = 0, region = 0;
			for (int i = 1; i <= 5; i++) {
				if (contador[i] > max) {
					max = contador[i];
					region = i;
				}
			}
			
			if (max == 0){
				cout << "No hay recetas cargadas.\n";
			}else cout << "La region con más recetas es: " << nombreRegion(region) << " (" << max << " recetas)\n";
			
			presionarEnter();
			break;
		}
		case '3': { //LEGAJO CON MAS RECETAS COMPARTIDAS
			int legajos[100] = {0};   // máximo razonable
			int cantidad[100] = {0};
			int total = 0;
			
			NodoReceta* actual = lista.inicio;
			
			while (actual != nullptr) {
				for (int i = 0; i < actual->receta.tlCompartidoCon; i++) {
					int leg = actual->receta.compartidoCon[i];
					
					bool encontrado = false;
					for (int j = 0; j < total; j++) {
						if (legajos[j] == leg) {
							cantidad[j]++;
							encontrado = true;
							break;
						}
					}
					if (!encontrado) {
						legajos[total] = leg;
						cantidad[total] = 1;
						total++;
					}
				}
				actual = actual->siguiente;
			}
			
			if (total == 0) {
				cout << "No hay recetas compartidas.\n";
			} else {
				int max = 0, pos = 0;
				for (int i = 0; i < total; i++) {
					if (cantidad[i] > max) {
						max = cantidad[i];
						pos = i;
					}
				}
				
				cout << "El legajo con mas recetas compartidas es: " << legajos[pos] << " (" << max << " recetas)\n";
			}
			
			presionarEnter();
			break;
		}
		case '4': { //RECETAS DE TRAD FAMILIAR
			int contador = 0;
			NodoReceta* actual = lista.inicio;
			
			while (actual != nullptr) {
				if (actual->receta.tradicionFamiliar)
					contador++;
				actual = actual->siguiente;
			}
			
			if (contador == 0) {
				cout << "No hay recetas de tradicion familiar.\n";
				presionarEnter();
				break;
			}
			
			cout << "Se encontraron " << contador << " recetas de tradicion familiar:\n\n";
			
			actual = lista.inicio;
			while (actual != nullptr) {
				if (actual->receta.tradicionFamiliar)
					cout << "- " << actual->receta.nombre << endl;
				actual = actual->siguiente;
			}
			
			presionarEnter();
			break;
		}
		}
		
	} while (opcion != 'X');

	limpiarPantalla();
}


// ===================== MENU PRINCIPAL =====================
/****************************************************
* Función: menuPrincipal
* Parámetros:
* - Ninguno
* Retorna:
* - void
* Descripción:
* Muestra el menú principal del sistema y permite
* acceder a los submenús de carga, consulta y
* estadísticas del recetario.
****************************************************/
void menuPrincipal(RecetarioLista &misRecetas) {
	char opcion;
	
	do {
		limpiarPantalla();
		cout << "\nRecetario Familiar\n";
		cout << "==========================\n";
		cout << "1.- Cargar Recetas\n";
		cout << "2.- Consultar Recetario\n";
		cout << "3.- Estadisticas del Recetario\n";
		cout << "X.- Salir de la aplicacion\n";
		cout << "Ingrese una opcion: ";
		cin >> opcion;
		opcion = toupper(opcion);
		
		switch (opcion) {
		case '1':{
			submenuCargarRecetas(misRecetas);
			break;
		}
		case '2':{
			if (misRecetas.cantRecetas == 0) {
				cout << "\nAun no hay recetas cargadas.\n";
				presionarEnter();
			} else {
				submenuConsultarRecetas(misRecetas);
			}
			break;
		}
		case '3': { // Submenú de Estadísticas
			if (misRecetas.cantRecetas == 0) {
				cout << "No hay recetas cargadas para mostrar estadisticas.\n";
				presionarEnter();
			} else {
				submenuEstadisticas(misRecetas);
			}
			break;
		}
		case 'X': {
			char confirm;
			cout << "\nDesea salir de la aplicacion? (S/N): ";
			cin >> confirm;
			confirm = toupper(confirm);
			
			if (confirm == 'S') {
				
				char guardar;
				cout << "\n¿Desea guardar el recetario antes de salir? (S/N): ";
				cin >> guardar;
				guardar = toupper(guardar);
				
				if (guardar == 'S') {
					if (strlen(nombreArchivoActual) == 0) {
						cout << "\nIngrese el nombre del archivo (.bin): ";
						cin >> nombreArchivoActual;
						strcat(nombreArchivoActual, ".bin");
					}
					guardarRecetarioBinario(misRecetas, nombreArchivoActual);
					cout << "=========================================" << endl;
					cout << "Recetario guardado correctamente en " << nombreArchivoActual << endl;
				}
				
				cout << " " << endl;
				cout << "=========================================" << endl;
				cout << "\nGracias por usar el Recetario Familiar.. Hasta pronto!\n";
				Sleep(2000);
				return;
			}
			break;
		}
		default:
			cout << "\nOpcion invalida.\n";
			presionarEnter();
		}
	} while (true);
}


// ===================== MAIN =====================
/****************************************************
* Función: main
* Parámetros:
* - Ninguno
* Retorna:
* - int : código de finalización del programa
* Descripción:
* Función principal del programa. Muestra la pantalla
* de bienvenida, valida el login del usuario y, si es
* correcto, permite acceder al menú principal.
****************************************************/
int main() {
	pantallaBienvenida();
	if (login()) {
		
		RecetarioLista recetario;
        inicializarRecetario(recetario, legajo);
		
		menuPrincipal(recetario);
	}
	return 0;
}
