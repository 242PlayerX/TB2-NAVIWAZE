#ifndef ESTIMACION_TIEMPO_H
#define ESTIMACION_TIEMPO_H

#include <iostream>
#include <string>
#include "Ruta.h"

using namespace std;

class EstimacionTiempo {
private:
    Ruta ruta;
    double tiempoMinutos;
    string nivelCongestion;

public:
    EstimacionTiempo(Ruta _ruta = Ruta(), double factorMinKm = 2.5) {
        this->ruta = _ruta;
        this->tiempoMinutos = this->ruta.getDistancia() * factorMinKm;
        this->determinarCongestion();
    }

    Ruta getRuta() const { return this->ruta; }
    double getTiempoMinutos() const { return this->tiempoMinutos; }
    string getNivelCongestion() const { return this->nivelCongestion; }

    void setRuta(Ruta _ruta) {
        this->ruta = _ruta;
        this->recalcular(2.5);
    }

    void setTiempoMinutos(double _tiempo) {
        this->tiempoMinutos = _tiempo;
        this->determinarCongestion();
    }

    void determinarCongestion() {
        if (this->tiempoMinutos < 10.0) {
            this->nivelCongestion = "Fluido";
        }
        else if (this->tiempoMinutos <= 25.0) {
            this->nivelCongestion = "Moderado";
        }
        else {
            this->nivelCongestion = "Pesado";
        }
    }

    void recalcular(double factorMinKm) {
        this->tiempoMinutos = this->ruta.getDistancia() * factorMinKm;
        this->determinarCongestion();
    }

    void mostrar() const {
        cout << "  [Ruta #" << this->ruta.getIdRuta() << "] "
            << this->ruta.getOrigen() << " -> " << this->ruta.getDestino()
            << " | Dist: " << this->ruta.getDistancia() << " km"
            << " | Tiempo Est.: " << this->tiempoMinutos << " min ("
            << this->nivelCongestion << ")\n";
    }
};

#endif