#ifndef COLA_GENERICA_H
#define COLA_GENERICA_H

#include <iostream>

using namespace std;

template <typename T>
class Nodo {
private:
    T dato;
    Nodo<T>* siguiente;

public:
    Nodo(T _dato) : dato(_dato), siguiente(nullptr) {}

    T getDato() const { return dato; }
    T& getDatoRef() { return dato; }
    void setDato(T _dato) { dato = _dato; }

    Nodo<T>* getSiguiente() const { return siguiente; }
    void setSiguiente(Nodo<T>* _siguiente) { siguiente = _siguiente; }
};

template <typename T>
class ColaGenerica {
private:
    Nodo<T>* frente;
    Nodo<T>* final;
    int cantidad;

public:
    ColaGenerica() : frente(nullptr), final(nullptr), cantidad(0) {}

    ColaGenerica(const ColaGenerica& otra) : frente(nullptr), final(nullptr), cantidad(0) {
        Nodo<T>* aux = otra.frente;
        while (aux != nullptr) {
            encolar(aux->getDato());
            aux = aux->getSiguiente();
        }
    }

    ColaGenerica& operator=(const ColaGenerica& otra) {
        if (this != &otra) {
            while (!vacia()) desencolar();
            Nodo<T>* aux = otra.frente;
            while (aux != nullptr) {
                encolar(aux->getDato());
                aux = aux->getSiguiente();
            }
        }
        return *this;
    }

    ~ColaGenerica() {
        while (!vacia()) {
            desencolar();
        }
    }

    bool vacia() const { return frente == nullptr; }
    int getCantidad() const { return cantidad; }
    Nodo<T>* getFrente() const { return frente; }

    void encolar(T elemento) {
        Nodo<T>* nuevo = new Nodo<T>(elemento);
        if (vacia()) {
            frente = final = nuevo;
        }
        else {
            final->setSiguiente(nuevo);
            final = nuevo;
        }
        cantidad++;
    }

    T desencolar() {
        if (vacia()) return T();
        Nodo<T>* aux = frente;
        T dato = aux->getDato();
        frente = frente->getSiguiente();
        if (frente == nullptr) {
            final = nullptr;
        }
        delete aux;
        cantidad--;
        return dato;
    }
};

#endif