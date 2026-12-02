#include <iostream>
#include "Asiento.h"
#include <cstring>
using namespace std;

Asiento::Asiento(){
 _idAsiento=0;
 _idAvion=0;
 strcpy(_numeroAsiento, "");
 _clase= ClaseServicio::TURISTA;
 _borrar=false;
}
 int Asiento::getIdAsiento() const {
    return _idAsiento;
 }
 void Asiento::setIdAsiento(int asientoNuevo){
    _idAsiento = asientoNuevo;
 }
 int Asiento::getIdAvion() const {
    return _idAvion;
 }
 void Asiento::setIdAvion(int idAvionNuevo){
    _idAvion = idAvionNuevo;
 }
 const char* Asiento::getNumeroAsiento() const {
    return _numeroAsiento;
 }
 void Asiento::setNumeroAsiento(const char* numeroAsiento){
    if (numeroAsiento!=nullptr && strlen(numeroAsiento)<=3){
    strcpy(_numeroAsiento, numeroAsiento);
    }
 }
 ClaseServicio Asiento::getClase() const {
  return _clase;
  }
 void Asiento::setClase(ClaseServicio claseNueva){
    _clase = claseNueva;
 }
 bool Asiento::getBorrar() const {
 return _borrar;
 }
 void Asiento::cargar(){
    int idAvionNuevo;
    cout<<"Ingresar ID del avion"<<endl;
    cin>>idAvionNuevo;
    setIdAvion(idAvionNuevo);

    char numeroAsiento[4];
    cout<<"Ingresar numero de asiento"<<endl;
    cin>>numeroAsiento;
    setNumeroAsiento(numeroAsiento);

    int claseNueva; //porque recibe un n�mero y despu�s ClaseServicio decide qu� clase es
    cout<<"Ingresa clase deseada"<<endl;
    cin>>claseNueva;

    if (claseNueva==1){
    setClase(ClaseServicio::TURISTA);
    }
    else if (claseNueva==2) {
    setClase(ClaseServicio::EJECUTIVA);
    }
    else {
    cout<<"Opci�n inv�lida"<<endl;
    }
  }
 void Asiento::mostrar() const {
    cout<<"ID de asiento: "<<getIdAsiento()<<endl;
    cout<<"ID de avi�n: "<<getIdAvion()<<endl;
    cout<<"N�mero de asiento: "<<getNumeroAsiento()<<endl;
    if (getClase()== ClaseServicio::TURISTA){
    cout<<"Clase de servicio: Turista"<<endl;
    }
    else if (getClase()== ClaseServicio::EJECUTIVA){
    cout<<"Clase de servicio: Ejecutiva"<<endl;
    }
  }
