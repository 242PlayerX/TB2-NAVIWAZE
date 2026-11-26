#ifndef LISTA_PUNTOS_INTERES_H
#define LISTA_PUNTOS_INTERES_H

#include "PuntoInteres.h"

class ListaPuntosInteres {
private:
    struct Nodo {
        PuntoInteres dato;
        Nodo* siguiente;

        Nodo(PuntoInteres p) {
            dato = p;
            siguiente = nullptr;
        }
    };

    Nodo* cabeza;
    int cantidad;

public:
    ListaPuntosInteres() {
        cabeza = nullptr;
        cantidad = 0;
    }

    ~ListaPuntosInteres() {
        limpiar();
    }

    void insertar(PuntoInteres punto) {
        Nodo* nuevo = new Nodo(punto);

        if (cabeza == nullptr) {
            cabeza = nuevo;
        }
        else {
            Nodo* actual = cabeza;

            while (actual->siguiente != nullptr) {
                actual = actual->siguiente;
            }

            actual->siguiente = nuevo;
        }

        cantidad++;
    }

    int getCantidad() const {
        return cantidad;
    }

    PuntoInteres obtener(int posicion) const {
        Nodo* actual = cabeza;

        for (int i = 0; i < posicion && actual != nullptr; i++) {
            actual = actual->siguiente;
        }

        if (actual != nullptr) {
            return actual->dato;
        }

        return PuntoInteres();
    }

    void limpiar() {
        Nodo* actual = cabeza;

        while (actual != nullptr) {
            Nodo* siguiente = actual->siguiente;
            delete actual;
            actual = siguiente;
        }

        cabeza = nullptr;
        cantidad = 0;
    }
};

#endif