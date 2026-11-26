#ifndef GESTOR_RUTAS_H
#define GESTOR_RUTAS_H

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include "Ruta.h"

using namespace std;

class GestorRutas {
private:
    Ruta rutas[100];
    int cantidadRutas;

public:
    GestorRutas() : cantidadRutas(0) {
        cargarDesdeArchivo("rutas.txt");
    }

    bool cargarDesdeArchivo(const string& nombreArchivo) {
        ifstream archivo(nombreArchivo);
        if (!archivo.is_open()) {
            cout << "\n  [!] Advertencia: No se pudo abrir " << nombreArchivo << endl;
            return false;
        }

        int id;
        string orig, dest;
        double dist;

        cantidadRutas = 0;
        while (archivo >> id >> quoted(orig) >> quoted(dest) >> dist) {
            if (cantidadRutas < 100) {
                rutas[cantidadRutas++] = Ruta(id, orig, dest, dist);
            }
        }
        archivo.close();
        return cantidadRutas > 0;
    }

    void buscarRuta(const string& origen, const string& destino, int indice = 0) {
        if (indice >= cantidadRutas) {
            cout << "\n  No se encontro una ruta directa entre " << origen << " y " << destino << ".\n";
            return;
        }

        if (rutas[indice].getOrigen() == origen && rutas[indice].getDestino() == destino) {
            cout << "\n  [Ruta Encontrada]\n";
            rutas[indice].mostrar();
            return;
        }

        buscarRuta(origen, destino, indice + 1);
    }

    int getCantidadRutas() const { return cantidadRutas; }
    Ruta getRuta(int i) const { return rutas[i]; }
};

#endif