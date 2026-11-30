#include <iostream>
#include "FechaHora.h"

using namespace std;

FechaHora::FechaHora() {
    _hora = 0;
    _minuto = 0;
    // _fecha se inicializa con el constructor por defecto de Fecha
}

Fecha FechaHora::getFecha() const { return _fecha; }
int FechaHora::getHora() const { return _hora; }
int FechaHora::getMinuto() const { return _minuto; }

bool FechaHora::esValida() const {
    if (!_fecha.esValida()) return false;
    if (_hora < 0 || _hora > 23) return false;
    if (_minuto < 0 || _minuto > 59) return false;
    return true;
}

// Minutos transcurridos desde el anio 1 (sirve para comparar y restar fechas)
int FechaHora::aMinutos() const {
    int anio = _fecha.getAnio();
    int mes = _fecha.getMes();
    int dia = _fecha.getDia();

    // dias acumulados al comienzo de cada mes (en un anio no bisiesto)
    int diasAcumulados[12] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};

    // dias de los anios completos anteriores (365 por anio + los bisiestos)
    int anioAnterior = anio - 1;
    int dias = anioAnterior * 365 + anioAnterior / 4 - anioAnterior / 100 + anioAnterior / 400;

    // dias de los meses completos anteriores + dia actual
    dias = dias + diasAcumulados[mes - 1] + dia;

    // si el anio es bisiesto y ya pasamos febrero, se suma el 29/02
    if (mes > 2 && ((anio % 4 == 0 && anio % 100 != 0) || anio % 400 == 0)) {
        dias++;
    }

    return dias * 24 * 60 + _hora * 60 + _minuto;
}

bool FechaHora::esAnterior(const FechaHora& otra) const {
    return aMinutos() < otra.aMinutos();
}

void FechaHora::cargar() {
    _fecha.cargar();

    do {
        cout << "Hora (0-23): ";
        cin >> _hora;
        cout << "Minuto (0-59): ";
        cin >> _minuto;

        if (_hora < 0 || _hora > 23 || _minuto < 0 || _minuto > 59) {
            cout << "Hora invalida. Intente de nuevo." << endl;
        }
    } while (_hora < 0 || _hora > 23 || _minuto < 0 || _minuto > 59);
}

void FechaHora::mostrar() const {
    _fecha.mostrar();
    cout << " ";
    if (_hora < 10) cout << "0";
    cout << _hora << ":";
    if (_minuto < 10) cout << "0";
    cout << _minuto;
}
