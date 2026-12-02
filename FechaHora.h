#ifndef FECHAHORA_H_INCLUDED
#define FECHAHORA_H_INCLUDED
#include "Fecha.h"

class FechaHora {
private:
    Fecha _fecha;
    int _hora;
    int _minuto;

public:
    FechaHora();
    FechaHora(Fecha fecha, int hora, int minuto);

    Fecha getFecha() const;
    int getHora() const;
    int getMinuto() const;

    bool esValida() const;
    long aMinutos() const;
    bool esAnterior(const FechaHora& otra) const;

    void cargar();
    void mostrar() const;
};

#endif
