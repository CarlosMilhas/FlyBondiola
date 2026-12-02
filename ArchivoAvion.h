#ifndef ARCHIVOAVION_H_INCLUDED
#define ARCHIVOAVION_H_INCLUDED
#include "Avion.h"

//el próximo ID (no posicion, no es lo mismo) registrado debe ser consecutivo al mayor ID utilizado, no al último registro activo.
// para encontrar un registro por id, se leen todos los registros y se van comparando los id con el id solicitado
// la lectura del archivo no se hace una vez para todos los archivos, sino una vez por cada archivo, si hay 5 achivos la lectura se ejecutaria 5 veces recorriendo las posiciones de 0 a 4

//_nombreArchivo	El nombre o ruta del archivo.
//aviones.dat	Todos los registros de aviones.
//ArchivoAvion	Administra esos registros

class ArchivoAvion {// esta clase administra (lee y escribe) el archivo binario (aviones.dat) que contiene los registros de aviones guardados
private:           // _nombreArchivo[30] es un atributo de ArchivoAvion que almacena el nombre de aviones.dat
    char _nombreArchivo[30];

public:
    ArchivoAvion();

    int cantidadDeRegistros();
    Avion leerRegistro(int pos); //Avion es el tipo de dato que devuelve e int pos es la posicion
};












#endif // ARCHIVOAVION_H_INCLUDED
