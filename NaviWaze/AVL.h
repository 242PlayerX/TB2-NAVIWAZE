#pragma once
#include <iostream>
#include <string>
#include <functional>
#include <algorithm>
#include <vector>

using namespace std;

template <typename T>
class AVL {
private:
    struct Nodo {
        T valor;
        Nodo* izq;
        Nodo* der;
        int altura;
        Nodo(T v) { valor = v; izq = nullptr; der = nullptr; altura = 1; }
    };

    Nodo* raiz;
    function<bool(T, T)> menor;
    function<string(T)> aviso;

    int altura(Nodo* n) {
        return n == nullptr ? 0 : n->altura;
    }

    int factor(Nodo* n) {
        return n == nullptr ? 0 : altura(n->izq) - altura(n->der);
    }

    void actualizarAltura(Nodo* n) {
        n->altura = 1 + max(altura(n->izq), altura(n->der));
    }

    Nodo* rotarDerecha(Nodo* y) {
        if (aviso)
            cout << "   >> Rotacion a la derecha en " << aviso(y->valor) << endl;
        Nodo* x = y->izq;
        y->izq = x->der;
        x->der = y;
        actualizarAltura(y);
        actualizarAltura(x);
        return x;
    }

    Nodo* rotarIzquierda(Nodo* x) {
        if (aviso)
            cout << "   >> Rotacion a la izquierda en " << aviso(x->valor) << endl;
        Nodo* y = x->der;
        x->der = y->izq;
        y->izq = x;
        actualizarAltura(x);
        actualizarAltura(y);
        return y;
    }

    Nodo* balancear(Nodo* n) {
        actualizarAltura(n);
        int f = factor(n);

        if (f > 1 && factor(n->izq) >= 0)
            return rotarDerecha(n);
        if (f > 1) {
            n->izq = rotarIzquierda(n->izq);
            return rotarDerecha(n);
        }
        if (f < -1 && factor(n->der) <= 0)
            return rotarIzquierda(n);
        if (f < -1) {
            n->der = rotarDerecha(n->der);
            return rotarIzquierda(n);
        }
        return n;
    }

    Nodo* insertar(Nodo* n, T valor) {
        if (n == nullptr) return new Nodo(valor);
        if (menor(valor, n->valor)) n->izq = insertar(n->izq, valor);
        else if (menor(n->valor, valor)) n->der = insertar(n->der, valor);
        else return n;
        return balancear(n);
    }

    Nodo* buscar(Nodo* n, T valor) {
        if (n == nullptr) return nullptr;
        if (menor(valor, n->valor)) return buscar(n->izq, valor);
        if (menor(n->valor, valor)) return buscar(n->der, valor);
        return n;
    }

    void inorden(Nodo* n, function<void(T)> accion) {
        if (n == nullptr) return;
        inorden(n->izq, accion);
        accion(n->valor);
        inorden(n->der, accion);
    }

    void dibujar(Nodo* n, int nivel, function<string(T)> texto) {
        if (n == nullptr) return;
        dibujar(n->der, nivel + 1, texto);
        cout << string(nivel * 7, ' ') << texto(n->valor) << " (bf " << factor(n) << ")" << endl;
        dibujar(n->izq, nivel + 1, texto);
    }

    void destruir(Nodo* n) {
        if (n == nullptr) return;
        destruir(n->izq);
        destruir(n->der);
        delete n;
    }

    int contarNodos(Nodo* n) {
        if (n == nullptr) return 0;
        return 1 + contarNodos(n->izq) + contarNodos(n->der);
    }

    void filtrarRec(Nodo* n, function<bool(T)> criterio, vector<T>& resultado) {
        if (n == nullptr) return;
        filtrarRec(n->izq, criterio, resultado);
        if (criterio(n->valor)) resultado.push_back(n->valor);
        filtrarRec(n->der, criterio, resultado);
    }

public:
    AVL(function<bool(T, T)> menor) {
        raiz = nullptr;
        this->menor = menor;
        this->aviso = nullptr;
    }

    ~AVL() {
        destruir(raiz);
    }

    void avisarRotaciones(function<string(T)> texto) {
        aviso = texto;
    }

    void vaciar() {
        destruir(raiz);
        raiz = nullptr;
    }

    void insertar(T valor) {
        raiz = insertar(raiz, valor);
    }

    bool buscar(T valor, T& salida) {
        Nodo* n = buscar(raiz, valor);
        if (n == nullptr) return false;
        salida = n->valor;
        return true;
    }

    void inorden(function<void(T)> accion) {
        inorden(raiz, accion);
    }

    void dibujar(function<string(T)> texto) {
        dibujar(raiz, 0, texto);
    }

    bool estaVacia() {
        return raiz == nullptr;
    }

    int altura() {
        return altura(raiz);
    }

    int cantidad() {
        return contarNodos(raiz);
    }

    vector<T> filtrar(function<bool(T)> criterio) {
        vector<T> resultado;
        filtrarRec(raiz, criterio, resultado);
        return resultado;
    }

    bool obtenerMinimo(T& salida) {
        if (raiz == nullptr) return false;
        Nodo* actual = raiz;
        while (actual->izq != nullptr) actual = actual->izq;
        salida = actual->valor;
        return true;
    }

    bool obtenerMaximo(T& salida) {
        if (raiz == nullptr) return false;
        Nodo* actual = raiz;
        while (actual->der != nullptr) actual = actual->der;
        salida = actual->valor;
        return true;
    }
};