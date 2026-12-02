#ifndef MENUCARGA_H
#define MENUCARGA_H
#include "Menu.h"

class MenuCarga : public Menu {
private:
    void altaAvion();
    void altaAsiento();
    void altaVuelo();
    void altaPasajero();
    void altaReserva();

public:
    MenuCarga();
    void run();
};

#endif
