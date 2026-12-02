#ifndef ARCHIVOASIENTO_H_INCLUDED
#define ARCHIVOASIENTO_H_INCLUDED
#include "Asiento.h"
#include "Avion.h"

class ArchivoAsiento{
 private:
  char _nombreArchivo[30];

 public:
    ArchivoAsiento();

    int cantidadDeAsientos();
    Asiento leerRegistro(int pos);
    int asientosPorAvion(Avion avion, ClaseServicio clase);
    bool agregarRegistro (Asiento& asiento); //se pasa por referencia así ArchivoAsiento le da un _idAsiento antes de guardarlo(modifica el original, no una copia), por si no tiene uno, se le asigna el siguiente disponible

 };

#endif // ARCHIVOASIENTO_H_INCLUDED
