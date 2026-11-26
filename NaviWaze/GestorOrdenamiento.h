#ifndef GESTOR_ORDENAMIENTO_H
#define GESTOR_ORDENAMIENTO_H

#include <iostream>
#include <iomanip>
#include <vector>
#include <functional>
#include "GestorRutas.h"
#include "EstimacionTiempo.h"
#include "RegistroHistorial.h" 

using namespace std;

class GestorOrdenamiento {
private:
    template <typename T>
    void intercambiar(vector<T>& lista, int a, int b) {
        T temp = lista[a];
        lista[a] = lista[b];
        lista[b] = temp;
    }

    template <typename T>
    int particionar(vector<T>& lista, int inicio, int fin, function<bool(const T&, const T&)> comparador) {
        T pivote = lista[fin];
        int i = inicio - 1;

        for (int j = inicio; j < fin; j++) {
            if (comparador(lista[j], pivote)) {
                i++;
                intercambiar(lista, i, j);
            }
        }
        intercambiar(lista, i + 1, fin);
        return i + 1;
    }

    template <typename T>
    void quickSortRecursivo(vector<T>& lista, int inicio, int fin, function<bool(const T&, const T&)> comparador) {
        if (inicio < fin) {
            int posPivote = particionar(lista, inicio, fin, comparador);
            quickSortRecursivo(lista, inicio, posPivote - 1, comparador);
            quickSortRecursivo(lista, posPivote + 1, fin, comparador);
        }
    }

public:
    GestorOrdenamiento() {}

    template <typename T>
    void ordenarConQuickSort(vector<T>& lista, function<bool(const T&, const T&)> comparador) {
        if (!lista.empty()) {
            quickSortRecursivo(lista, 0, static_cast<int>(lista.size()) - 1, comparador);
        }
    }

    void ordenarRutasPorTiempo(GestorRutas& gRutas) {
        int n = gRutas.getCantidadRutas();
        if (n == 0) {
            cout << "No hay rutas cargadas.\n";
            return;
        }

        vector<EstimacionTiempo> estimaciones;
        for (int i = 0; i < n; i++) {
            estimaciones.push_back(EstimacionTiempo(gRutas.getRuta(i), 1.5)); // 40 km/h = 1.5 min/km
        }

        auto compararPorTiempo = [](const EstimacionTiempo& a, const EstimacionTiempo& b) -> bool {
            return a.getTiempoMinutos() <= b.getTiempoMinutos();
            };

        ordenarConQuickSort<EstimacionTiempo>(estimaciones, compararPorTiempo);

        for (size_t i = 0; i < estimaciones.size(); i++) {
            estimaciones[i].mostrar();
        }
        cout << "-------------------------------------------------------\n";
    }

    void ordenarHistorialPorIdDesc(vector<RegistroHistorial>& registros) {

        auto compararIdDesc = [](const RegistroHistorial& a, const RegistroHistorial& b) -> bool {
            return a.getIdHistorial() >= b.getIdHistorial();
            };

        ordenarConQuickSort<RegistroHistorial>(registros, compararIdDesc);
    }
};

#endif