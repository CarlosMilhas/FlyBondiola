#include <iostream>
#include <cstring>
#include "MenuVuelos.h"
#include "Avion.h"

using namespace std;

void MenuVuelos::ejecutar() {
    int opcion;

    do {
        cout << endl;
        cout << "----- VUELOS -----" << endl;
        cout << "1 - Alta de vuelo" << endl;
        cout << "2 - Modificar precio" << endl;
        cout << "3 - Baja de vuelo" << endl;
        cout << "4 - Listar vuelos" << endl;
        cout << "5 - Buscar vuelo por numero" << endl;
        cout << "0 - Volver" << endl;
        cout << "Opcion: ";
        cin >> opcion;
        cout << endl;

        switch (opcion) {
            case 1:
                alta();
                break;
            case 2:
                modificarPrecio();
                break;
            case 3:
                baja();
                break;
            case 4:
                _archivo.listar();
                break;
            case 5:
                buscarPorNumero();
                break;
            case 0:
                break;
            default:
                cout << "Opcion invalida." << endl;
                break;
        }
    } while (opcion != 0);
}

void MenuVuelos::alta() {
    Vuelo vuelo;
    vuelo.cargar();   // ya garantiza que la llegada sea posterior a la salida
    vuelo.setIdVuelo(_archivo.proximoId());

    // Validacion: origen distinto de destino
    if (strcmp(vuelo.getOrigen(), vuelo.getDestino()) == 0) {
        cout << "El origen y el destino no pueden ser iguales. El vuelo no se guardo." << endl;
        return;
    }

    // Validacion: el avion existe y no esta en mantenimiento
    Avion avion;
    int i = 0;
    bool existeAvion = false;
    while (avion.leerDisco(i)) {
        if (avion.getIdAvion() == vuelo.getIdAvion()) {
            existeAvion = true;
            break;
        }
        i++;
    }

    if (!existeAvion) {
        cout << "No existe un avion con ese ID. El vuelo no se guardo." << endl;
        return;
    }

    if (avion.getEstado() == EstadoAvion::MANTENIMIENTO) {
        cout << "El avion esta en mantenimiento. El vuelo no se guardo." << endl;
        return;
    }

    // PENDIENTE (depende de B8): validar que el avion tenga asientos cargados

    // Validacion: el avion no puede tener otro vuelo en el mismo horario
    int posCruce = _archivo.buscarCruce(vuelo);
    if (posCruce != -1) {
        Vuelo choque = _archivo.leer(posCruce);
        cout << "El avion ya tiene asignado el vuelo " << choque.getNumeroVuelo()
             << " en ese horario. El vuelo no se guardo." << endl;
        return;
    }

    if (_archivo.agregar(vuelo)) {
        cout << "Vuelo guardado correctamente. ID asignado: " << vuelo.getIdVuelo() << endl;
    } else {
        cout << "Error al guardar el vuelo." << endl;
    }
}

void MenuVuelos::modificarPrecio() {
    int id;
    cout << "ID del vuelo: ";
    cin >> id;

    int pos = _archivo.buscarPorId(id);
    if (pos == -1) {
        cout << "No se encontro un vuelo con ese ID." << endl;
        return;
    }

    Vuelo vuelo = _archivo.leer(pos);
    cout << "Vuelo " << vuelo.getNumeroVuelo() << " - precio actual: $" << vuelo.getPrecioBase() << endl;

    float nuevoPrecio;
    do {
        cout << "Nuevo precio base: ";
        cin >> nuevoPrecio;
    } while (nuevoPrecio <= 0);

    vuelo.setPrecioBase(nuevoPrecio);

    if (_archivo.modificar(vuelo, pos)) {
        cout << "Precio actualizado." << endl;
    } else {
        cout << "Error al actualizar el precio." << endl;
    }
}

void MenuVuelos::baja() {
    int id;
    cout << "ID del vuelo a dar de baja: ";
    cin >> id;

    if (_archivo.bajaLogica(id)) {
        cout << "Vuelo dado de baja." << endl;
    } else {
        cout << "No se encontro un vuelo con ese ID." << endl;
    }
}

void MenuVuelos::buscarPorNumero() {
    char numero[8];
    cout << "Numero de vuelo: ";
    cin.ignore();
    cin.getline(numero, 8);

    int pos = _archivo.buscarPorNumero(numero);
    if (pos == -1) {
        cout << "No se encontro un vuelo con ese numero." << endl;
        return;
    }

    Vuelo vuelo = _archivo.leer(pos);
    vuelo.mostrar();
    cout << "Precio Turista:   $" << vuelo.precioSegunClase(ClaseServicio::TURISTA) << endl;
    cout << "Precio Ejecutiva: $" << vuelo.precioSegunClase(ClaseServicio::EJECUTIVA) << endl;
    // PENDIENTE (depende de reservas): ocupacion del vuelo
}
