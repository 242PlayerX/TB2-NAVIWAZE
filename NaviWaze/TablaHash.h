#ifndef TABLA_HASH_H
#define TABLA_HASH_H

#include <iostream>
#include <vector>
#include <functional>

using namespace std;

template <typename T>
class TablaHash {
private:
    struct EntradaHash {
        int clave;
        T valor;
        bool ocupado;
        bool borrado;

        EntradaHash() : clave(-1), ocupado(false), borrado(false) {}
    };

    vector<EntradaHash> tabla;
    int tamano;
    int cantidad;

    int funcionHashCompleja(int clave) const {
        unsigned int x = static_cast<unsigned int>(clave);
        x = ((x >> 16) ^ x) * 0x45d9f3b;
        x = ((x >> 16) ^ x) * 0x45d9f3b;
        x = (x >> 16) ^ x;
        return static_cast<int>(x % tamano);
    }

public:
    TablaHash(int cap = 31) {
        this->tamano = cap;
        this->cantidad = 0;
        tabla.resize(tamano);
    }

    bool insertar(int clave, const T& valor) {
        if (cantidad >= tamano) return false;

        int pos = funcionHashCompleja(clave);
        int inicio = pos;

        while (tabla[pos].ocupado && !tabla[pos].borrado) {
            if (tabla[pos].clave == clave) {
                tabla[pos].valor = valor;
                return true;
            }
            pos = (pos + 1) % tamano;
            if (pos == inicio) return false;
        }

        tabla[pos].clave = clave;
        tabla[pos].valor = valor;
        tabla[pos].ocupado = true;
        tabla[pos].borrado = false;
        cantidad++;
        return true;
    }

    int buscarPosicion(int clave) const {
        int pos = funcionHashCompleja(clave);
        int inicio = pos;

        for (int i = 0; i < tamano; i++) {
            if (!tabla[pos].ocupado && !tabla[pos].borrado) return -1;
            if (tabla[pos].ocupado && !tabla[pos].borrado && tabla[pos].clave == clave) return pos;
            pos = (pos + 1) % tamano;
            if (pos == inicio) break;
        }
        return -1;
    }

    T* obtener(int clave) {
        int pos = buscarPosicion(clave);
        if (pos == -1) return nullptr;
        return &tabla[pos].valor;
    }

    bool eliminar(int clave) {
        int pos = buscarPosicion(clave);
        if (pos == -1) return false;
        tabla[pos].ocupado = false;
        tabla[pos].borrado = true;
        cantidad--;
        return true;
    }

    vector<T> filtrarConLambda(function<bool(const T&)> criterio) const {
        vector<T> resultados;
        for (int i = 0; i < tamano; i++) {
            if (tabla[i].ocupado && !tabla[i].borrado) {
                if (criterio(tabla[i].valor)) {
                    resultados.push_back(tabla[i].valor);
                }
            }
        }
        return resultados;
    }

    double obtenerFactorCarga() const {
        return static_cast<double>(cantidad) / static_cast<double>(tamano);
    }

    vector<T> exportarActivos() const {
        vector<T> activos;
        for (int i = 0; i < tamano; i++) {
            if (tabla[i].ocupado && !tabla[i].borrado) {
                activos.push_back(tabla[i].valor);
            }
        }
        return activos;
    }

    void mostrarEstadoTabla(function<void(const T&)> imprimir) const {
        cout << "\n=== TABLA HASH (Capacidad: " << tamano
            << " | Ocupados: " << cantidad
            << " | Carga: " << obtenerFactorCarga() * 100 << "%) ===\n";
        for (int i = 0; i < tamano; i++) {
            cout << "Slot [" << i << "]: ";
            if (tabla[i].ocupado && !tabla[i].borrado) {
                imprimir(tabla[i].valor);
            }
            else if (tabla[i].borrado) {
                cout << "<ELIMINADO>\n";
            }
            else {
                cout << "Vacio\n";
            }
        }
    }
};

#endif