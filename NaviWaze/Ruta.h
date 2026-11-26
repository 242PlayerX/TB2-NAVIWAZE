#ifndef RUTA_H
#define RUTA_H

#include <iostream>
#include <string>

using namespace std;

class Ruta {
private:
    int idRuta;
    string origen;
    string destino;
    double distancia;

public:
    Ruta(int _id = 0, string _orig = "", string _dest = "", double _dist = 0.0)
        : idRuta(_id), origen(_orig), destino(_dest), distancia(_dist) {
    }

    int getIdRuta() const { return idRuta; }
    string getOrigen() const { return origen; }
    string getDestino() const { return destino; }
    double getDistancia() const { return distancia; }

    void mostrar() const {
        cout << " Ruta #" << idRuta << ": " << origen << " -> " << destino
            << " (" << distancia << " km)\n";
    }
};

#endif