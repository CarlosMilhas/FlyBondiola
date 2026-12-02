#include "FechaHora.h"
#include <iostream>
using namespace std;

FechaHora::FechaHora(){
    _hora = 0;
    _minuto = 0;
}

FechaHora::FechaHora(Fecha fecha, int hora, int minuto){
    _fecha = fecha;
    _hora = hora;
    _minuto = minuto;
}

Fecha FechaHora::getFecha() const { return _fecha; }
int FechaHora::getHora() const { return _hora; }
int FechaHora::getMinuto() const { return _minuto; }

bool FechaHora::esValida() const {
    return _fecha.esValida() &&
           _hora >= 0 && _hora <= 23 &&
           _minuto >= 0 && _minuto <= 59;
}

void FechaHora::cargar(){
    _fecha.cargar();

    bool horaOk;

    do {
        cout << "Hora (0-23): ";
        cin >> _hora;
        cout << "Minuto (0-59): ";
        cin >> _minuto;

        horaOk = _fecha.esValida();

        if (!horaOk)
        {
            cout << "Hora invalida, ingresela de nuevo." << endl;
        }
    } while (!horaOk);
}

void FechaHora::mostrar() const
{
    _fecha.mostrar();
    cout << " ";

    if (_hora < 10)
    {
        cout << "0";
    }
    cout << _hora << ":";

    if (_minuto < 10)
    {
        cout << "0";
    }
    cout << _minuto;
}
