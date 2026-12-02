/* #include <iostream>
#include "Consola.h"
#include "Avion.h"
#include "Asiento.h"
#include "Reserva.h"
#include "Vuelo.h"
#include "Pasajero.h"
#include <iostream>
#include "Menu.h"
using namespace std;
Consola consola;
Avion avion;
Asiento asiento;
Reserva reserva;
Vuelo vuelo;
Pasajero pasajero;
Menu menu;




 Consola::Consola()
    : Menu(2){


        {
    setItem(1, "Cargar datos");
    setItem(2, "Consultas");

}
   
    cout<<"�BIENVENIDO A FLYBONDIOLA!"<<endl;
    cout<<"---MEN� PRINCIPAL---"<<endl;
    cout<<"1. Cargar datos"<<endl;
    cout<<"2. Consultas"<<endl;
    int opcion;
    cin>>opcion;
    do {
    switch (opcion){
    case 1: menuCarga();
    break;
    case 2: menuConsultas();
    break;
    }
  }while (opcion<1 || opcion>2);
}
void Consola::menuCarga(){
    cout<<"1. Alta de avion"<<endl;
    cout<<"2. Alta de asiento"<<endl;
    cout<<"3. Alta de vuelo"<<endl;
    cout<<"4. Alta de pasajero"<<endl;
    cout<<"5. Alta de reserva"<<endl;
    int opcion;
    cin>>opcion;
    do {
    switch (opcion){
    case 1: avion.cargar();
    break;
    case 2: asiento.cargar();
    break;
    case 3: vuelo.cargar();
    break;
    case 4: pasajero.cargar();
    break;
    case 5: reserva.cargar();
    break;
    }
  }while (opcion<1 || opcion>5);
}

void Consola::menuConsultas(){
    cout<<"Consulta de avion"<<endl;
    cout<<"Consulta de vuelo"<<endl;
    cout<<"Consulta de asientos disponibles de un vuelo"<<endl;
    cout<<"Consulta de pasaeros"<<endl;
    cout<<"Consulta de reservas"<<endl;
    cin>>opcion;
    do {
    switch (opcion){
    case 1: consola.consultaDeAvion();
    break;
    case 2: consola.consultaVuelo();
    break;
    case 3: consultaAsientoDisponibles();
    break;
    case 4: consultaPasajeros();
    break;
    case 5: consultaReservas();
    break;
    }
  }while (opcion<1 || opcion>5);
}
void Consola::consultaDeAvion(){
    cout<<"Por matricula"<<endl;
    cout<<"Por estado operativo"<<endl;
    cout<<"Por modelo"<<endl;
    cin>>opcion;
    do {
    switch (opcion){
    case 1: avion.getMatricula();
    break;
    case 2: avion.getEstadoAvion()
    break;
    case 3: avion.getModelo();
    break;
    }
  }while (opcion<1 || opcion>3);
}
}
void Consola::consultaVuelo(){
    cout<<"Por rango de fechas"<<endl;
    cout<<"Por origen y destino"<<endl;
    cout<<"Por avion asignado"<<endl;
    cout<<"Por estado del vuelo"<<endl;
    cin>>opcion;
    do {
    switch (opcion){
    case 1:
    break;
    case 2:
    break;
    case 3:
    break;
    }
  }while (opcion<1 || opcion>4);
}


void Consola::consultaAsientosDisponibles(){
    //por clase de servicio
}

void Consola::consultaPasajeros(){
    cout<<"Por DNI"<<endl;
    cout<<"Por apellido"<<endl;
    cout<<"Por rango de edad"<<endl;
    cin>>opcion;
    do {
    switch (opcion){
    case 1:
    break;
    case 2:
    break;
    case 3:
    break;
    }
  }while (opcion<1 || opcion>3);
}

void Consola::consultaReservas(){
    cout<<"Por pasajero"<<endl;
    cout<<"Por vuelo"<<endl;
    cout<<"Por rango de fechas"<<endl;
    cout<<"Por estado de la reserva"<<endl;
    cin>>opcion;
    do {
    switch (opcion){
    case 1:
    break;
    case 2:
    break;
    case 3:
    break;
    }
  }while (opcion<1 || opcion>4);
}


 */