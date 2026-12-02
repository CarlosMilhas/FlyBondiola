#include <iostream>
#include <cstring>
#include "Avion.h"
using namespace std;

Avion::Avion(){
 _idAvion=0;
 strcpy(_matricula, "");
 strcpy(_modelo, "");
 _estado= EstadoAvion::DISPONIBLE;
 _borrar=false;
}

int Avion::getIdAvion() const {
 return _idAvion;
}
void Avion::setIdAvion(int idNuevo){
 _idAvion = idNuevo;
}
const char* Avion::getMatricula() const {
 return _matricula;
}
void Avion::setMatricula(const char* matriculanueva){
  if(matriculanueva!=nullptr && strlen(matriculanueva)<=9){
    strcpy(_matricula, matriculanueva);
   }
}
const char* Avion::getModelo() const {
 return _modelo;
}
void Avion::setModelo(const char* modeloNuevo){
  if(modeloNuevo!=nullptr && strlen(modeloNuevo)<=29){
    strcpy(_modelo,modeloNuevo);
  }
}
 EstadoAvion Avion::getEstado() const {
 return _estado;
}
 void Avion::setEstado(EstadoAvion estadoNuevo){
  _estado = estadoNuevo;
}
bool Avion::estaDisponible() const {
 if (_estado == EstadoAvion::DISPONIBLE){
    return true;
   }
 else {
    return false;
   }
}

 void Avion::cargar(){
    int idNuevo;
    cout<<"Ingresar ID del avión: "<<endl;
    cin>>idNuevo;
    setIdAvion(idNuevo);

    char matricula[10];
    cout<<"Ingrese número de matrícula: "<<endl;
    cin>>matricula;
    setMatricula(matricula);

    char modelo [30];
    cout<<"Ingresar modelo del avión: "<<endl;
    cin>>modelo;
    setModelo(modelo);

    int estadoNuevo;
    do {
    cout<<"Estado del avión: "<<endl;
    cout<<"1. Disponible"<<endl;
    cout<<"2. En vuelo"<<endl;
    cout<<"3. En mantenimiento"<<endl;
    cin>>estadoNuevo;
    if (estadoNuevo==1){
    setEstado(EstadoAvion::DISPONIBLE);
    }
    else if (estadoNuevo==2){
    setEstado(EstadoAvion::EN_VUELO);
    }
    else if (estadoNuevo==3){
    setEstado(EstadoAvion::MANTENIMIENTO);
    }
    else{
    cout<<"Opción inválida"<<endl;
    }
    } while (estadoNuevo>3 || estadoNuevo<1);
  }

 void Avion::mostrar() const {
    cout<<"ID de avión: "<<getIdAvion()<<endl;
    cout<<"Matrícula del avión: "<<getMatricula()<<endl;
    cout<<"Modelo del avión: "<<getModelo()<<endl;
    //estadoNuevo es una variable local de cargar(). No se usa directamente acá
    //Entonces se consulta el estado que quedó guardado en EstadoAvion y se devuelve
    if (getEstado()==EstadoAvion::DISPONIBLE){
    cout<<"Estado del avión: Disponible"<<endl; //no se usa getEstadoAvion porque cout intenta imprimir directamente el enum.
    }                                          //En los if si se puede usar getEstadoAvion porque compara valores
    else if (getEstado()==EstadoAvion::EN_VUELO){
    cout<<"Estado del avión: En vuelo"<<endl;
    }
    else if (getEstado()==EstadoAvion::MANTENIMIENTO){
   cout<<"Estado del avión: En mantenimiento"<<endl;
    }
  }
