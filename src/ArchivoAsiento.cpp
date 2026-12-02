#include "ArchivoAsiento.h"
#include <cstdio>
#include <cstring>

ArchivoAsiento::ArchivoAsiento(){
strcpy (_nombreArchivo, "asientos.dat");
}

int ArchivoAsiento::cantidadDeAsientos(){ //obtiene el tamaño del archivo y calcula cuántos registros contiene
FILE* p;
p = fopen (_nombreArchivo, "rb");
if (p==NULL){
    return 0;
}
fseek(p, 0, SEEK_END);
long asientosTotales = ftell(p);
fclose(p);

return asientosTotales/sizeof(Asiento);
}

Asiento ArchivoAsiento::leerRegistro(int pos){
FILE* p;
p = fopen (_nombreArchivo,"rb");
if (p==NULL){
    return Asiento(); //devuelve un asiento vacío si no se pudo abrir
}
if (pos<0 || pos>=cantidadDeAsientos()){ //es por si la posicion es menor a 0 o si es igual o mayor a los asientos totales
    fclose(p);
    return Asiento();
}
//fseek(p, desplazamiento, origen);
//del archivo p, se calcula el desplazamiento posicion*tam del registro, comienza desde el principio del archivo
fseek(p, pos * sizeof(Asiento), SEEK_SET); //ubica el puntero del archivo exactamente al comienzo del asiento que queremos leer, sin tener que recorrer los registros anteriores

Asiento reg; //se declara un objeto que reciba lo que vamos a leer del archivo

//para leer el archivo se necesita fread(direccion_memoria del objeto, tamaño_elemento, cantidad_elementos, archivo);
if (fread(&reg, sizeof(Asiento), 1, p) != 1){ //si lo lee devuelve 1, sino, devuelve Asiento
    fclose(p);
    return Asiento();
};
fclose(p);
return reg; //reg es el objeto de tipo Asiento que recibió los datos leídos mediante fread()
}

int ArchivoAsiento::asientosPorAvion(Avion avion, ClaseServicio clase){
 int contador = 0; //aumenta cuando haya un asiento con el mismo ID de avión y la clase recibidas
 int asientosTotales = cantidadDeAsientos(); //indica cuántos asientos hay en el archivo. Para saber cuándo termina el recorrido.

 Asiento asiento; //se crea el objeto Asiento que va a recibir los datos que se lean
 FILE* p; //se crea p, de tipo FILE, que va a servir para trabajar con el archivo
  p = fopen (_nombreArchivo,"rb"); //se abre de manera binaria el archivo
  if (p==NULL){ //se chequea que se haya podido abrir, sino devuelve 0
    return 0;
  }                                    //fread devuelve la cantidad de elementos leidos correctamente
 for (int i=0; i<asientosTotales;i++){ //se hace un for donde solo una vez se abre el archivo y se chequean las condiciones
  if(fread(&asiento, sizeof(Asiento), 1, p)!=1){ //primero que se pueda abrir, luego toma la direc de mem de asiento, el tamaño de asiento, la cant de asientos que solicitamos leer y el archivo
    fclose(p);
    return 0;
 }
  if(avion.getIdAvion()==asiento.getIdAvion() && asiento.getIdAsiento()!=0 && !asiento.getBorrar() && asiento.getClase()==clase){
    contador++; //el chequeo de que sea el mismo idavion del asiento con el idavion del avion recibido, si sí, aumenta el conteo
   }
  }
  fclose(p); //se cierra y devuelve el resultado
  return contador;
}

bool ArchivoAsiento::agregarRegistro(Asiento& asiento){
 FILE* p;
 p = fopen (_nombreArchivo, "ab");
 if (p==NULL){
    return false;
 }
 asiento.setIdAsiento(cantidadDeAsientos()+1); //le asigna el id al obejto tomando de referencia el ultimo asiento de cantidaddeetc + 1 (el que le corresponderia)
 if(fwrite(&asiento, sizeof(asiento), 1, p)!=1){ //se tienen en cuenta los registros que están dados de baja logicamente
    fclose(p);
    return false;
    }
    fclose(p);
    return true;
}











