#ifndef FECHA_H_INCLUDED
#define FECHA_H_INCLUDED

class Fecha {
private:
    int _dia;
    int _mes;
    int _anio;

    int diasDelMes(int mes) const;   // dias que tiene ese mes en el anio de ESTA fecha
    void agregarDia();

public:
    Fecha();
    Fecha(int dia, int mes, int anio);

    int getDia() const;
    int getMes() const;
    int getAnio() const;
    int diasDelMes() const;
    bool esBisiesto() const;
    int aDias() const;
    void agregarDias(int cantidadDias);
    bool esValida() const;
    void cargar();
    void mostrar() const;
};

#endif // FECHA_H_INCLUDED
