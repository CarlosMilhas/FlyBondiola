#include <iostream>
using namespace std;
#include "Pasajero.h"
#include <cstring>

Pasajero::Pasajero()
{
    _idPasajero = 0;
}


//TODO AutoIncremento
/* int Pasajero::getIdPasajero() const{
    _idPasajero = 
} */

int Pasajero::getIdPasajero() const
{
    return _idPasajero;
}
const char *Pasajero::getDni() const
{
    return _dni;
}
const char *Pasajero::getNombre() const
{
    return _nombre;
}
const char *Pasajero::getApellido() const
{
    return _apellido;
}
const char *Pasajero::getEmail() const
{
    return _email;
}
const char *Pasajero::getTelefono() const
{
    return _telefono;
}
Fecha Pasajero::getFechaNacimiento() const
{
    return _fechaNacimiento;
}

void Pasajero::setDni(const char *valor)
{
    strcpy(_dni, valor);
}

void Pasajero::setNombre(const char *valor) { strcpy(_nombre, valor); }
void Pasajero::setApellido(const char *valor) { strcpy(_apellido, valor); }
void Pasajero::setFechaNacimiento(Fecha valor) { _fechaNacimiento = valor; }

// TODO cargar mostrar escribirDisco leerDisco
void Pasajero::cargar()
{

    // ejemplo
    // cout << "Ingrese el nombre del pasajero: ";
    // cin.getline(_nombre, 30);
}
void Pasajero::mostrar() const
{

    // ejemplo
    // cout << "Nombre: " << _nombre << endl;
    // cout << "Apellido: " << _apellido << endl;
}

bool Pasajero::escribirDisco(int pos)
{

    // TODO ver

    FILE *p = fopen("Pasajeros.dat", "rb+");
    if (p == NULL)
        p = fopen("Pasajeros.dat", "wb");
    if (p == NULL)
        return false;

    if (pos < 0)
        fseek(p, 0, SEEK_END);
    else
        fseek(p, pos * sizeof(Pasajero), SEEK_SET);

    bool ok = fwrite(this, sizeof(Pasajero), 1, p) == 1;
    fclose(p);
    return ok;
}
bool Pasajero::leerDisco(int pos)
{
    // TODO ver
    FILE *p = fopen("Pasajeros.dat", "rb");
    if (p == NULL)
        return false;
    fseek(p, pos * sizeof(Pasajero), SEEK_SET);
    bool ok = fread(this, sizeof(Pasajero), 1, p) == 1;
    fclose(p);
    return ok;
}