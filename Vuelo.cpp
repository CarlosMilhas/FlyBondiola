#include <iostream>
#include <cstdio>
#include <cstring>
#include "Vuelo.h"

using namespace std;

static const char* ARCHIVO_VUELOS = "vuelos.dat";

// ---------------------------------------------------------------
// Funciones auxiliares (solo visibles en este .cpp)
// ---------------------------------------------------------------

static const char* estadoATexto(EstadoVuelo e) {
    switch (e) {
        case EstadoVuelo::PROGRAMADO: return "Programado";
        case EstadoVuelo::REALIZADO:  return "Realizado";
        case EstadoVuelo::DEMORADO:   return "Demorado";
        case EstadoVuelo::CANCELADO:  return "Cancelado";
        default:                      return "Desconocido";
    }
}

// ---------------------------------------------------------------
// Constructor
// ---------------------------------------------------------------
Vuelo::Vuelo() {
    _idVuelo = 0;
    _numeroVuelo[0] = '\0';
    _origen[0] = '\0';
    _destino[0] = '\0';
    _idAvion = 0;
    _estadoVuelo = EstadoVuelo::PROGRAMADO;
    _precioBase = 0;
    _borrar = false;
    // _salida y _llegada se inicializan con el constructor por defecto de FechaHora
}

// ---------------------------------------------------------------
// Getters
// ---------------------------------------------------------------
int Vuelo::getIdVuelo() const { return _idVuelo; }
const char* Vuelo::getNumeroVuelo() const { return _numeroVuelo; }
const char* Vuelo::getOrigen() const { return _origen; }
const char* Vuelo::getDestino() const { return _destino; }
FechaHora Vuelo::getSalida() const { return _salida; }
FechaHora Vuelo::getLlegada() const { return _llegada; }
int Vuelo::getIdAvion() const { return _idAvion; }
EstadoVuelo Vuelo::getEstadoVuelo() const { return _estadoVuelo; }
float Vuelo::getPrecioBase() const { return _precioBase; }
bool Vuelo::getBorrar() const { return _borrar; }

// ---------------------------------------------------------------
// Setters
// ---------------------------------------------------------------
void Vuelo::setIdVuelo(int valor) { _idVuelo = valor; }

void Vuelo::setNumeroVuelo(const char* valor) {
    strncpy(_numeroVuelo, valor, sizeof(_numeroVuelo) - 1);
    _numeroVuelo[sizeof(_numeroVuelo) - 1] = '\0';
}

void Vuelo::setOrigen(const char* valor) {
    strncpy(_origen, valor, sizeof(_origen) - 1);
    _origen[sizeof(_origen) - 1] = '\0';
}

void Vuelo::setDestino(const char* valor) {
    strncpy(_destino, valor, sizeof(_destino) - 1);
    _destino[sizeof(_destino) - 1] = '\0';
}

void Vuelo::setIdAvion(int valor) { _idAvion = valor; }
void Vuelo::setPrecioBase(float valor) { _precioBase = valor; }
void Vuelo::setBorrar(bool valor) { _borrar = valor; }
void Vuelo::setSalida(FechaHora valor) { _salida = valor; }
void Vuelo::setLlegada(FechaHora valor) { _llegada = valor; }
void Vuelo::setEstadoVuelo(EstadoVuelo valor) { _estadoVuelo = valor; }

// ---------------------------------------------------------------
// Logica de negocio
// ---------------------------------------------------------------

// Duracion del vuelo en minutos (llegada - salida)
int Vuelo::getDuracionEnMinutos() const {
    return _llegada.aMinutos() - _salida.aMinutos();
}

// La llegada debe ser posterior a la salida
bool Vuelo::horariosValidos() const {
    return _llegada.aMinutos() > _salida.aMinutos();
}

// Dos vuelos se superponen si usan el mismo avion y sus intervalos se pisan
bool Vuelo::seSuperponeCon(const Vuelo& otro) const {
    if (_idAvion != otro._idAvion) return false;

    int ini1 = _salida.aMinutos();
    int fin1 = _llegada.aMinutos();
    int ini2 = otro._salida.aMinutos();
    int fin2 = otro._llegada.aMinutos();

    return ini1 < fin2 && ini2 < fin1;
}

// Precio final segun la clase de servicio
float Vuelo::precioSegunClase(ClaseServicio clase) const {
    switch (clase) {
        case ClaseServicio::TURISTA:   return _precioBase;
        case ClaseServicio::EJECUTIVA: return _precioBase * 2.0f;
        default:                       return _precioBase;
    }
}

// ---------------------------------------------------------------
// Entrada / salida por consola
// ---------------------------------------------------------------
void Vuelo::cargar() {
    cin.ignore();

    cout << "Numero de vuelo: ";
    cin.getline(_numeroVuelo, 8);

    cout << "Origen: ";
    cin.getline(_origen, 50);

    cout << "Destino: ";
    cin.getline(_destino, 50);

    do {
        cout << "--- Salida ---" << endl;
        _salida.cargar();
        cout << "--- Llegada ---" << endl;
        _llegada.cargar();

        if (!horariosValidos()) {
            cout << "La llegada debe ser posterior a la salida. Intente de nuevo." << endl;
        }
    } while (!horariosValidos());

    cout << "ID de avion: ";
    cin >> _idAvion;

    _estadoVuelo = EstadoVuelo::PROGRAMADO;

    do {
        cout << "Precio base: ";
        cin >> _precioBase;
    } while (_precioBase <= 0);

    _borrar = false;
}

void Vuelo::mostrar() const {
    cout << "ID vuelo:     " << _idVuelo << endl;
    cout << "Numero:       " << _numeroVuelo << endl;
    cout << "Origen:       " << _origen << endl;
    cout << "Destino:      " << _destino << endl;
    cout << "Salida:       ";
    _salida.mostrar();
    cout << endl;
    cout << "Llegada:      ";
    _llegada.mostrar();
    cout << endl;
    cout << "Duracion:     " << getDuracionEnMinutos() << " min" << endl;
    cout << "ID avion:     " << _idAvion << endl;
    cout << "Estado:       " << estadoATexto(_estadoVuelo) << endl;
    cout << "Precio base:  $" << _precioBase << endl;
}

// ---------------------------------------------------------------
// Persistencia en disco
// ---------------------------------------------------------------

// pos >= 0 : sobrescribe el registro en esa posicion
// pos == -1: agrega un registro nuevo al final
bool Vuelo::escribirDisco(int pos) {
    FILE* p;
    if (pos == -1) {
        p = fopen(ARCHIVO_VUELOS, "ab");
    } else {
        p = fopen(ARCHIVO_VUELOS, "rb+");
    }
    if (p == nullptr) return false;

    if (pos != -1) {
        fseek(p, pos * sizeof(Vuelo), SEEK_SET);
    }

    bool ok = fwrite(this, sizeof(Vuelo), 1, p) == 1;
    fclose(p);
    return ok;
}

bool Vuelo::leerDisco(int pos) {
    FILE* p = fopen(ARCHIVO_VUELOS, "rb");
    if (p == nullptr) return false;

    fseek(p, pos * sizeof(Vuelo), SEEK_SET);
    bool ok = fread(this, sizeof(Vuelo), 1, p) == 1;
    fclose(p);
    return ok;
}
