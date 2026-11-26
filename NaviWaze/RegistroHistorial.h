#ifndef REGISTRO_HISTORIAL_H
#define REGISTRO_HISTORIAL_H

#include <iostream>
#include <string>

using namespace std;

class RegistroHistorial {
private:
    int idHistorial;
    string accion;
    string detalle;
    string marcaTiempo;

public:
    RegistroHistorial(int _id = 0, string _accion = "Consulta", string _detalle = "Detalle", string _tiempo = "12:00")
        : idHistorial(_id), accion(_accion), detalle(_detalle), marcaTiempo(_tiempo) {
    }

    RegistroHistorial(string _accion, string _detalle)
        : idHistorial(1), accion(_accion), detalle(_detalle), marcaTiempo("12:00") {
    }

    int getIdHistorial() const { return idHistorial; }
    string getAccion() const { return accion; }
    string getDetalle() const { return detalle; }
    string getMarcaTiempo() const { return marcaTiempo; }

    void setIdHistorial(int _id) { idHistorial = _id; }
    void setAccion(string _acc) { accion = _acc; }
    void setDetalle(string _det) { detalle = _det; }
    void setMarcaTiempo(string _m) { marcaTiempo = _m; }

    void mostrar() const {
        cout << "  [" << marcaTiempo << "] ID #" << idHistorial
            << " | Accion: " << accion << " | Detalle: " << detalle << endl;
    }

    void mostrarLog() const {
        mostrar();
    }
};

#endif