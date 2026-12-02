#include "Fecha.h"
#include <iostream>
using namespace std;

// Fecha "vacia": 01/01/1900. Hace falta para que cualquier Fecha
// (por ejemplo la de un Vuelo recien construido) nunca tenga basura.
Fecha::Fecha(){
    _dia = 1;
    _mes = 1;
    _anio = 1900;
}

// Guarda lo que le pasan, SIN corregirlo. Para saber si la fecha es
// correcta se pregunta despues con esValida().
Fecha::Fecha(int dia, int mes, int anio){
    _dia = dia;
    _mes = mes;
    _anio = anio;
}

int Fecha::getDia() const { return _dia; }
int Fecha::getMes() const { return _mes; }
int Fecha::getAnio() const { return _anio; }

bool Fecha::esValida() const {
    if (_anio <= 0 || _mes < 1 || _mes > 12 || _dia < 1 || _dia > 31)
    {
        return false;
    }

    return _dia <= diasDelMes(_mes);
}

// Un solo lugar donde esta la tabla de dias por mes
// (antes estaba repetida en el constructor y en agregarDia).
int Fecha::diasDelMes(int mes) const {
    int dias[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (mes == 2 && (_anio % 4 == 0 && _anio % 100 != 0 || _anio % 400 == 0))
        dias[1] = 29;
    return dias[mes - 1];
}

// Pide la fecha hasta que sea valida.
void Fecha::cargar(){
    do
    {
        cout << "Dia: ";
        cin >> _dia;
        cout << "Mes: ";
        cin >> _mes;
        cout << "Anio: ";
        cin >> _anio;

        if (!esValida())
        {
            cout << "Fecha invalida, ingresela de nuevo." << endl;
        }
    } while (!esValida());
}

// Muestra DD/MM/AAAA con cero adelante cuando hace falta.
void Fecha::mostrar() const
{
    if (_dia < 10)
    {
        cout << "0";
    }
    cout << _dia << "/";

    if (_mes < 10)
    {
        cout << "0";
    }
    cout << _mes << "/" << _anio;
}
