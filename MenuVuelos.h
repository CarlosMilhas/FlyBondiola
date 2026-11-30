#ifndef MENUVUELOS_H
#define MENUVUELOS_H

#include "ArchivoVuelo.h"

class MenuVuelos {
private:
    ArchivoVuelo _archivo;

    void alta();
    void modificarPrecio();
    void baja();
    void buscarPorNumero();

public:
    void ejecutar();
};

#endif
