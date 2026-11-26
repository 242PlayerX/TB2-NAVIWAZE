#ifndef FILTRO_HISTORIAL_H
#define FILTRO_HISTORIAL_H

#include <iostream>
#include <string>
#include <functional>
#include "RegistroHistorial.h"

using namespace std;

class FiltroHistorial {
private:
    string criterio;
    string valorFiltro;

public:
    FiltroHistorial(string c = "Todos", string val = "") : criterio(c), valorFiltro(val) {}

    string getCriterio() const { return criterio; }
    string getValorFiltro() const { return valorFiltro; }

    void setCriterio(string c) { criterio = c; }
    void setValorFiltro(string val) { valorFiltro = val; }

    function<bool(const RegistroHistorial&)> obtenerPredicadoLambda() const {
        string crit = this->criterio;
        string val = this->valorFiltro;

        return [crit, val](const RegistroHistorial& reg) -> bool {
            if (crit == "Todos" || val.empty()) return true;
            if (crit == "Accion") return reg.getAccion() == val;
            if (crit == "Detalle") return reg.getDetalle().find(val) != string::npos;
            return true;
            };
    }
};

#endif