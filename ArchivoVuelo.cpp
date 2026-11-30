#include <iostream>
#include <cstdio>
#include <cstring>
#include "ArchivoVuelo.h"

using namespace std;

// Cantidad de registros guardados en vuelos.dat (incluye los dados de baja)
int ArchivoVuelo::contarRegistros() {
    FILE* p = fopen("vuelos.dat", "rb");
    if (p == nullptr) return 0;

    fseek(p, 0, SEEK_END);
    int bytes = ftell(p);
    fclose(p);

    return bytes / sizeof(Vuelo);
}

// Los registros nunca se eliminan fisicamente (baja logica), por eso
// cantidad + 1 siempre es un id que no se uso antes
int ArchivoVuelo::proximoId() {
    return contarRegistros() + 1;
}

Vuelo ArchivoVuelo::leer(int pos) {
    Vuelo vuelo;
    vuelo.leerDisco(pos);
    return vuelo;
}

bool ArchivoVuelo::agregar(Vuelo vuelo) {
    return vuelo.escribirDisco(-1);
}

bool ArchivoVuelo::modificar(Vuelo vuelo, int pos) {
    return vuelo.escribirDisco(pos);
}

// Devuelve la posicion del vuelo (sin contar los dados de baja) o -1 si no existe
int ArchivoVuelo::buscarPorId(int id) {
    int cantidad = contarRegistros();

    for (int i = 0; i < cantidad; i++) {
        Vuelo vuelo = leer(i);
        if (!vuelo.getBorrar() && vuelo.getIdVuelo() == id) {
            return i;
        }
    }
    return -1;
}

int ArchivoVuelo::buscarPorNumero(const char* numero) {
    int cantidad = contarRegistros();

    for (int i = 0; i < cantidad; i++) {
        Vuelo vuelo = leer(i);
        if (!vuelo.getBorrar() && strcmp(vuelo.getNumeroVuelo(), numero) == 0) {
            return i;
        }
    }
    return -1;
}

bool ArchivoVuelo::bajaLogica(int id) {
    int pos = buscarPorId(id);
    if (pos == -1) return false;

    Vuelo vuelo = leer(pos);
    vuelo.setBorrar(true);
    return modificar(vuelo, pos);
}

// Busca otro vuelo del mismo avion que se superponga en horario.
// Ignora los dados de baja y los cancelados. posIgnorar sirve para
// no compararse consigo mismo cuando se modifica un vuelo existente.
// Devuelve la posicion del vuelo que choca, o -1 si no hay cruce.
int ArchivoVuelo::buscarCruce(const Vuelo& vuelo, int posIgnorar) {
    int cantidad = contarRegistros();

    for (int i = 0; i < cantidad; i++) {
        if (i == posIgnorar) continue;

        Vuelo otro = leer(i);
        if (otro.getBorrar()) continue;
        if (otro.getEstadoVuelo() == EstadoVuelo::CANCELADO) continue;

        if (vuelo.seSuperponeCon(otro)) {
            return i;
        }
    }
    return -1;
}

void ArchivoVuelo::listar() {
    int cantidad = contarRegistros();
    int mostrados = 0;

    for (int i = 0; i < cantidad; i++) {
        Vuelo vuelo = leer(i);
        if (!vuelo.getBorrar()) {
            vuelo.mostrar();
            cout << "-----------------------" << endl;
            mostrados++;
        }
    }

    if (mostrados == 0) {
        cout << "No hay vuelos cargados." << endl;
    }
}
