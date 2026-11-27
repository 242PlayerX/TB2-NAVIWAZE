#pragma once
#include <vector>
#include <functional>

using namespace std;

template <typename T>
class OrdenamientoAvanzado {
private:
    static void fusionar(vector<T>& lista, int izq, int med, int der, function<bool(T, T)> menorIgual) {
        vector<T> izquierda, derecha;
        for (int x = izq; x <= med; x++)
            izquierda.push_back(lista[x]);
        for (int x = med + 1; x <= der; x++)
            derecha.push_back(lista[x]);

        int i = 0, j = 0, k = izq;
        while (i < (int)izquierda.size() && j < (int)derecha.size()) {
            if (menorIgual(izquierda[i], derecha[j]))
                lista[k++] = izquierda[i++];
            else
                lista[k++] = derecha[j++];
        }
        while (i < (int)izquierda.size()) lista[k++] = izquierda[i++];
        while (j < (int)derecha.size()) lista[k++] = derecha[j++];
    }

    static void intercambiar(vector<T>& lista, int a, int b) {
        T temporal = lista[a];
        lista[a] = lista[b];
        lista[b] = temporal;
    }

    static int particionar(vector<T>& lista, int inicio, int fin, function<bool(T, T)> menorIgual) {
        T pivote = lista[fin];
        int i = inicio - 1;
        for (int j = inicio; j < fin; j++) {
            if (menorIgual(lista[j], pivote)) {
                i++;
                intercambiar(lista, i, j);
            }
        }
        intercambiar(lista, i + 1, fin);
        return i + 1;
    }

    static void heapify(vector<T>& lista, int n, int i, function<bool(T, T)> menor) {
        int mayor = i;
        int izq = 2 * i + 1;
        int der = 2 * i + 2;

        if (izq < n && menor(lista[mayor], lista[izq]))
            mayor = izq;
        if (der < n && menor(lista[mayor], lista[der]))
            mayor = der;

        if (mayor != i) {
            intercambiar(lista, i, mayor);
            heapify(lista, n, mayor, menor);
        }
    }

public:
    static void ordenarPorMezcla(vector<T>& lista, int izq, int der, function<bool(T, T)> menorIgual) {
        if (izq >= der) return;
        int med = izq + (der - izq) / 2;
        ordenarPorMezcla(lista, izq, med, menorIgual);
        ordenarPorMezcla(lista, med + 1, der, menorIgual);
        fusionar(lista, izq, med, der, menorIgual);
    }

    static void ordenarRapido(vector<T>& lista, int inicio, int fin, function<bool(T, T)> menorIgual) {
        if (inicio < fin) {
            int posPivote = particionar(lista, inicio, fin, menorIgual);
            ordenarRapido(lista, inicio, posPivote - 1, menorIgual);
            ordenarRapido(lista, posPivote + 1, fin, menorIgual);
        }
    }

    static void ordenarHeap(vector<T>& lista, function<bool(T, T)> menor) {
        int n = (int)lista.size();
        for (int i = n / 2 - 1; i >= 0; i--)
            heapify(lista, n, i, menor);

        for (int i = n - 1; i > 0; i--) {
            intercambiar(lista, 0, i);
            heapify(lista, i, 0, menor);
        }
    }

    static bool estaOrdenado(vector<T>& lista, function<bool(T, T)> menorIgual) {
        for (int i = 1; i < (int)lista.size(); i++) {
            if (!menorIgual(lista[i - 1], lista[i]))
                return false;
        }
        return true;
    }
};