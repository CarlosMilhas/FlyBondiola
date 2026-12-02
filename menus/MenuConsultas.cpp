#include "MenuConsultas.h"
#include <iostream>

using namespace std;

MenuConsultas::MenuConsultas() : Menu(5)
{
    setItem(1, "Consulta de aviones");
    setItem(2, "Consulta de vuelos");
    setItem(3, "Consulta de asientos disponibles");
    setItem(4, "Consulta de pasajeros");
    setItem(5, "Consulta de reservas");
}

void MenuConsultas::run()
{
    int opcion;

    do {
        dibujarMenu();
        opcion = obtenerRespuesta();

        switch (opcion)
        {
            case 1: consultaDeAviones(); break;
            case 2: consultaDeVuelos(); break;
            case 3: consultaAsientosDisponibles(); break;
            case 4: consultaDePasajeros(); break;
            case 5: consultaDeReservas(); break;
        }
    } while (opcion != 0);
}

void MenuConsultas::consultaDeAviones()
{
    Menu menu(3);
    menu.setItem(1, "Por matricula");
    menu.setItem(2, "Por estado operativo");
    menu.setItem(3, "Por modelo");

    int opcion;

    do {
        menu.dibujarMenu();
        opcion = menu.obtenerRespuesta();

        switch (opcion)
        {
            case 1: cout << "[aviones por matricula]" << endl; break;
            case 2: cout << "[aviones por estado]" << endl; break;
            case 3: cout << "[aviones por modelo]" << endl; break;
        }
    } while (opcion != 0);
}

void MenuConsultas::consultaDeVuelos()
{
    Menu menu(4);
    menu.setItem(1, "Por rango de fechas");
    menu.setItem(2, "Por origen y destino");
    menu.setItem(3, "Por avion asignado");
    menu.setItem(4, "Por estado del vuelo");

    int opcion;

    do {
        menu.dibujarMenu();
        opcion = menu.obtenerRespuesta();

        switch (opcion)
        {
            case 1: cout << "[vuelos por rango de fechas]" << endl; break;
            case 2: cout << "[vuelos por origen y destino]" << endl; break;
            case 3: cout << "[vuelos por avion]" << endl; break;
            case 4: cout << "[vuelos por estado]" << endl; break;
        }
    } while (opcion != 0);
}

void MenuConsultas::consultaAsientosDisponibles()
{
    Menu menu(2);
    menu.setItem(1, "Clase turista");
    menu.setItem(2, "Clase ejecutiva");

    int opcion;

    do {
        menu.dibujarMenu();
        opcion = menu.obtenerRespuesta();

        switch (opcion)
        {
            case 1: cout << "[asientos turista disponibles]" << endl; break;
            case 2: cout << "[asientos ejecutiva disponibles]" << endl; break;
        }
    } while (opcion != 0);
}

void MenuConsultas::consultaDePasajeros()
{
    Menu menu(3);
    menu.setItem(1, "Por DNI");
    menu.setItem(2, "Por apellido");
    menu.setItem(3, "Por rango de edad");

    int opcion;

    do {
        menu.dibujarMenu();
        opcion = menu.obtenerRespuesta();

        switch (opcion)
        {
            case 1: cout << "[pasajero por DNI]" << endl; break;
            case 2: cout << "[pasajeros por apellido]" << endl; break;
            case 3: cout << "[pasajeros por rango de edad]" << endl; break;
        }
    } while (opcion != 0);
}

void MenuConsultas::consultaDeReservas()
{
    Menu menu(4);
    menu.setItem(1, "Por pasajero");
    menu.setItem(2, "Por vuelo");
    menu.setItem(3, "Por rango de fechas");
    menu.setItem(4, "Por estado de la reserva");

    int opcion;

    do {
        menu.dibujarMenu();
        opcion = menu.obtenerRespuesta();

        switch (opcion)
        {
            case 1: cout << "[reservas por pasajero]" << endl; break;
            case 2: cout << "[reservas por vuelo]" << endl; break;
            case 3: cout << "[reservas por rango de fechas]" << endl; break;
            case 4: cout << "[reservas por estado]" << endl; break;
        }
    } while (opcion != 0);
}
