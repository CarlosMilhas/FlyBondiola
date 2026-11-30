#include <iostream>
#include <cstdio>
#include <cstring>
#include "Avion.h"

using namespace std;

static const char* ARCHIVO_AVIONES = "aviones.dat";

static const char* estadoATexto(EstadoAvion e) {
    switch (e) {
        case EstadoAvion::DISPONIBLE:    return "Disponible";
        case EstadoAvion::EN_VUELO:      return "En vuelo";
        case EstadoAvion::MANTENIMIENTO: return "Mantenimiento";
        default:                         return "Desconocido";
    }
}

// ---------------------------------------------------------------
// Constructor
// ---------------------------------------------------------------
Avion::Avion() {
    _idAvion = 0;
    _matricula[0] = '\0';
    _modelo[0] = '\0';
    _estado = EstadoAvion::DISPONIBLE;
    _borrar = false;
}

// ---------------------------------------------------------------
// Getters
// ---------------------------------------------------------------
int Avion::getIdAvion() const { return _idAvion; }
const char* Avion::getMatricula() const { return _matricula; }
const char* Avion::getModelo() const { return _modelo; }
EstadoAvion Avion::getEstado() const { return _estado; }

// ---------------------------------------------------------------
// Setters
// ---------------------------------------------------------------
void Avion::setIdAvion(int valor) { _idAvion = valor; }

void Avion::setMatricula(const char* valor) {
    strncpy(_matricula, valor, sizeof(_matricula) - 1);
    _matricula[sizeof(_matricula) - 1] = '\0';
}

void Avion::setModelo(const char* valor) {
    strncpy(_modelo, valor, sizeof(_modelo) - 1);
    _modelo[sizeof(_modelo) - 1] = '\0';
}

void Avion::setEstado(EstadoAvion valor) { _estado = valor; }

// ---------------------------------------------------------------
// Logica
// ---------------------------------------------------------------
bool Avion::estaDisponible() const {
    return _estado == EstadoAvion::DISPONIBLE;
}

// ---------------------------------------------------------------
// Entrada / salida por consola
// ---------------------------------------------------------------
void Avion::cargar() {
    char texto[50];

    cout << "ID de avion: ";
    cin >> _idAvion;
    cin.ignore();

    cout << "Matricula: ";
    cin.getline(texto, 50);
    setMatricula(texto);

    cout << "Modelo: ";
    cin.getline(texto, 50);
    setModelo(texto);

    int estado;
    do {
        cout << "Estado (1-Disponible, 2-En vuelo, 3-Mantenimiento): ";
        cin >> estado;
    } while (estado < 1 || estado > 3);
    _estado = (EstadoAvion)estado;

    _borrar = false;
}

void Avion::mostrar() const {
    cout << "ID avion:   " << _idAvion << endl;
    cout << "Matricula:  " << _matricula << endl;
    cout << "Modelo:     " << _modelo << endl;
    cout << "Estado:     " << estadoATexto(_estado) << endl;
}

// ---------------------------------------------------------------
// Persistencia en disco
// ---------------------------------------------------------------

// pos >= 0 : sobrescribe el registro en esa posicion
// pos == -1: agrega un registro nuevo al final
bool Avion::escribirDisco(int pos) {
    FILE* p;
    if (pos == -1) {
        p = fopen(ARCHIVO_AVIONES, "ab");
    } else {
        p = fopen(ARCHIVO_AVIONES, "rb+");
    }
    if (p == nullptr) return false;

    if (pos != -1) {
        fseek(p, pos * sizeof(Avion), SEEK_SET);
    }

    bool ok = fwrite(this, sizeof(Avion), 1, p) == 1;
    fclose(p);
    return ok;
}

bool Avion::leerDisco(int pos) {
    FILE* p = fopen(ARCHIVO_AVIONES, "rb");
    if (p == nullptr) return false;

    fseek(p, pos * sizeof(Avion), SEEK_SET);
    bool ok = fread(this, sizeof(Avion), 1, p) == 1;
    fclose(p);
    return ok;
}
