#include "MenuCarga.h"
#include <iostream>

using namespace std;

MenuCarga::MenuCarga() : Menu(5)
{
    setItem(1, "Alta de avion");
    setItem(2, "Alta de asiento");
    setItem(3, "Alta de vuelo");
    setItem(4, "Alta de pasajero");
    setItem(5, "Alta de reserva");
}

void MenuCarga::run()
{
    int opcion;

    do {
        dibujarMenu();
        opcion = obtenerRespuesta();

        switch (opcion)
        {
            case 1: altaAvion(); break;
            case 2: altaAsiento(); break;
            case 3: altaVuelo(); break;
            case 4: altaPasajero(); break;
            case 5: altaReserva(); break;
        }
    } while (opcion != 0);
}

void MenuCarga::altaAvion()
{
    cout << "[alta de avion]" << endl;
}

void MenuCarga::altaAsiento()
{
    cout << "[alta de asiento]" << endl;
}

void MenuCarga::altaVuelo()
{
    cout << "[alta de vuelo]" << endl;
}

void MenuCarga::altaPasajero()
{
    cout << "[alta de pasajero]" << endl;
}

void MenuCarga::altaReserva()
{
    cout << "[alta de reserva]" << endl;
}
