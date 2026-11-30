#ifndef ARCHIVOVUELO_H
#define ARCHIVOVUELO_H

#include "Vuelo.h"

class ArchivoVuelo {
public:
    int contarRegistros();
    int proximoId();

    Vuelo leer(int pos);
    bool agregar(Vuelo vuelo);
    bool modificar(Vuelo vuelo, int pos);

    int buscarPorId(int id);
    int buscarPorNumero(const char* numero);
    bool bajaLogica(int id);

    int buscarCruce(const Vuelo& vuelo, int posIgnorar = -1);

    void listar();
};

#endif
