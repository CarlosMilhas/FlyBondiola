#include <iostream>
#include "Menu.h"
#include "Avion.h"
#include "MenuVuelos.h"

using namespace std;

// ---------------------------------------------------------------
// Menu principal
// ---------------------------------------------------------------
void Menu::ejecutar() {
    int opcion;

    do {
        cout << endl;
        cout << "===== GESTION DE AEROLINEAS =====" << endl;
        cout << "1 - Aviones" << endl;
        cout << "2 - Vuelos" << endl;
        cout << "0 - Salir" << endl;
        cout << "Opcion: ";
        cin >> opcion;
        cout << endl;

        switch (opcion) {
            case 1:
                menuAviones();
                break;
            case 2: {
                MenuVuelos menuVuelos;
                menuVuelos.ejecutar();
                break;
            }
            case 0:
                cout << "Hasta luego!" << endl;
                break;
            default:
                cout << "Opcion invalida." << endl;
                break;
        }
    } while (opcion != 0);
}

// ---------------------------------------------------------------
// Submenu de aviones
// ---------------------------------------------------------------
void Menu::menuAviones() {
    int opcion;

    do {
        cout << endl;
        cout << "----- AVIONES -----" << endl;
        cout << "1 - Cargar avion" << endl;
        cout << "2 - Listar aviones" << endl;
        cout << "0 - Volver" << endl;
        cout << "Opcion: ";
        cin >> opcion;
        cout << endl;

        switch (opcion) {
            case 1:
                cargarAvion();
                break;
            case 2:
                listarAviones();
                break;
            case 0:
                break;
            default:
                cout << "Opcion invalida." << endl;
                break;
        }
    } while (opcion != 0);
}

// ---------------------------------------------------------------
// Acciones de aviones
// ---------------------------------------------------------------
void Menu::cargarAvion() {
    Avion avion;
    avion.cargar();

    if (avion.escribirDisco(-1)) {
        cout << "Avion guardado correctamente." << endl;
    } else {
        cout << "Error al guardar el avion." << endl;
    }
}

void Menu::listarAviones() {
    Avion avion;
    int i = 0;

    while (avion.leerDisco(i)) {
        avion.mostrar();
        cout << "-----------------------" << endl;
        i++;
    }

    if (i == 0) {
        cout << "No hay aviones cargados." << endl;
    }
}
