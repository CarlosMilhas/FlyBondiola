#include <iostream>
#include "Fecha.h"

using namespace std;

Fecha::Fecha() {
    _dia = 1;
    _mes = 1;
    _anio = 2000;
}

Fecha::Fecha(int dia, int mes, int anio) {
    _dia = dia;
    _mes = mes;
    _anio = anio;
}

int Fecha::getDia() const { return _dia; }
int Fecha::getMes() const { return _mes; }
int Fecha::getAnio() const { return _anio; }

bool Fecha::esValida() const {
    if (_anio < 1900 || _anio > 2100) return false;
    if (_mes < 1 || _mes > 12) return false;

    int diasMes;
    if (_mes == 2) {
        diasMes = 29;
    } else if (_mes == 4 || _mes == 6 || _mes == 9 || _mes == 11) {
        diasMes = 30;
    } else {
        diasMes = 31;
    }

    return _dia >= 1 && _dia <= diasMes;
}

void Fecha::cargar() {
    do {
        cout << "Dia: ";
        cin >> _dia;
        cout << "Mes: ";
        cin >> _mes;
        cout << "Anio: ";
        cin >> _anio;

        if (!esValida()) {
            cout << "Fecha invalida. Intente de nuevo." << endl;
        }
    } while (!esValida());
}

void Fecha::mostrar() const {
    if (_dia < 10) cout << "0";
    cout << _dia << "/";
    if (_mes < 10) cout << "0";
    cout << _mes << "/" << _anio;
}
