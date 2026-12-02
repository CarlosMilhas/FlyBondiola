#ifndef MENUCONSULTAS_H
#define MENUCONSULTAS_H
#include "Menu.h"

class MenuConsultas : public Menu {
private:
    void consultaDeAviones();
    void consultaDeVuelos();
    void consultaAsientosDisponibles();
    void consultaDePasajeros();
    void consultaDeReservas();

public:
    MenuConsultas();
    void run();
};

#endif
