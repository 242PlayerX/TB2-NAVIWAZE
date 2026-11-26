#ifndef RUTA_ALTERNATIVA_H
#define RUTA_ALTERNATIVA_H

#include <iostream>
#include <string>

using namespace std;

class RutaAlternativa {
private:
    string origen;
    string intermedio;
    string destino;
    double distancia;

public:
    RutaAlternativa(
        string _origen = "",
        string _intermedio = "",
        string _destino = "",
        double _distancia = 0.0
    )
        : origen(_origen),
        intermedio(_intermedio),
        destino(_destino),
        distancia(_distancia) {
    }

    string getOrigen() const {
        return origen;
    }

    string getIntermedio() const {
        return intermedio;
    }

    string getDestino() const {
        return destino;
    }

    double getDistancia() const {
        return distancia;
    }

    void mostrar() const {

        cout << " "
            << origen
            << " -> "
            << intermedio
            << " -> "
            << destino
            << " | "
            << distancia
            << " km\n";
    }
};

#endif