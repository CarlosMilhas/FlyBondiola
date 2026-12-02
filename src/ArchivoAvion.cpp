#include "ArchivoAvion.h"
#include "Avion.h"
#include <cstring>
#include <cstdio>
//rb abre un archivo binario para lectura (read binary).
//wb abre un archivo binario para escritura (write binary). Si el archivo ya existe, elimina su contenido anterior.

ArchivoAvion::ArchivoAvion() {// _nombreArchivo es un atributo que almacena el texto (nombre) "aviones.dat"
  strcpy(_nombreArchivo, "aviones.dat"); //"aviones.dat" es un archivo fisico con registros, literal de cadena de caracteres (string literal).
}
//FILE es un tipo de dato que permite representar un archivo mediante la biblioteca <cstdio>.
//* declara un puntero. p es el nombre de la variable que contiene ese puntero y no apunta directamente a los datos ni a la ubicación física del archivo
//sino a una estructura interna (FILE) que permite trabajar con el archivo abierto.

 int ArchivoAvion::cantidadDeRegistros(){
    FILE* p; //p recibe el puntero que devuelve fopen()
    p = fopen(_nombreArchivo, "rb"); //fopen() intenta abrir aviones.dat. Si lo consigue, devuelve un puntero (lo guarda p)a una estructura FILE.
    if (p == NULL){ //quien mantiene información necesaria para operar con el archivo, como su estado y la posición del indicador de lectura o escritura.
    return 0; //si no se puede abrir el archivo, da null, devuelve 0
}
    fseek(p, 0, SEEK_END);//lleva al indicador al final del archivo para saber el tamaño total del archivo
    long bytes = ftell(p); //deuvelve la posicion actual del intdicador, medida en bytes, para saber los bytes totales del archivo
    fclose(p); //se cierra el archivo luego de consultar su tamaño

    return bytes/sizeof(Avion); //tamaño total del archivo en bytes dividido tamaño de un registro avion
}

bool escribirDisco(int); //guarda el objeto en una posicion del archivo
bool leerDisco(int); //recupera el objeto desde una etc
