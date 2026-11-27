#pragma once
#include <vector>
#include <functional>

using namespace std;

template <typename T>
class BusquedaBinaria {
public:
    static int buscarExacto(vector<T>& lista, T buscado, function<int(T, T)> comparar) {
        int inicio = 0;
        int fin = (int)lista.size() - 1;
        while (inicio <= fin) {
            int medio = (inicio + fin) / 2;
            int cmp = comparar(lista[medio], buscado);
            if (cmp == 0) return medio;
            else if (cmp < 0) inicio = medio + 1;
            else fin = medio - 1;
        }
        return -1;
    }

    static int busquedaBinariaMejor(vector<T>& lista, function<bool(T)> cumpleUmbral) {
        int noEncontrado = -1;
        int inicio = 0;
        int fin = (int)lista.size() - 1;
        int resultado = noEncontrado;

        while (inicio <= fin) {
            int medio = (inicio + fin) / 2;
            if (cumpleUmbral(lista[medio])) {
                resultado = medio;
                fin = medio - 1;
            }
            else {
                inicio = medio + 1;
            }
        }
        return resultado;
    }
};