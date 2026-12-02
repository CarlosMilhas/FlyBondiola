#include "MenuPrincipal.h"
#include "MenuCarga.h"
#include "MenuConsultas.h"
#include <iostream>

using namespace std;

MenuPrincipal::MenuPrincipal() : Menu(2)
{
    setItem(1, "Cargar datos");
    setItem(2, "Consultas");
}

void MenuPrincipal::run()
{
    int opcion;

    cout << "BIENVENIDO A FLYBONDIOLA" << endl;

    do {
        dibujarMenu();
        opcion = obtenerRespuesta();

        switch (opcion)
        {
            case 1: { MenuCarga menu; menu.run(); break; }
            case 2: { MenuConsultas menu; menu.run(); break; }
        }
    } while (opcion != 0);
}
