#ifndef GESTOR_REPORTES_H
#define GESTOR_REPORTES_H

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include "ColaGenerica.h"
#include "ReporteTrafico.h"

using namespace std;

class GestorReportes {
private:
    ColaGenerica<ReporteTrafico> colaReportes;

public:
    GestorReportes() {}

    void agregarReporte(const ReporteTrafico& reporte) {
        colaReportes.encolar(reporte);

        ofstream archivo("Reportes.txt", ios::app);
        if (archivo.is_open()) {
            archivo << reporte.idReporte << " "
                << quoted(reporte.tipoReporte) << " "
                << quoted(reporte.zona) << " "
                << quoted(reporte.gravedad) << " "
                << quoted(reporte.idUsuario) << " "
                << quoted(reporte.cantComentarios > 0 ? reporte.comentarios[0] : "Sin comentarios") << "\n";
            archivo.close();
        }
    }

    void agregarReporte(string tipo, string zona, int gravedad, int idUsuario, string comentario = "") {
        static int contadorId = 1;
        ReporteTrafico rep(contadorId++, tipo, zona, to_string(gravedad), to_string(idUsuario));
        if (!comentario.empty()) {
            rep.agregarComentario(comentario);
        }
        agregarReporte(rep);
    }

    void agregarReporte(int id, string tipo, string zona, string gravedad, string idUsuario) {
        ReporteTrafico rep(id, tipo, zona, gravedad, idUsuario);
        agregarReporte(rep);
    }

    void registrarReporte(int id, string tipo, string zona, string gravedad, string idUsuario, string comentario = "") {
        ReporteTrafico nuevo(id, tipo, zona, gravedad, idUsuario);
        if (!comentario.empty()) {
            nuevo.agregarComentario(comentario);
        }
        agregarReporte(nuevo);
    }

    void listarReportes() const {
        if (colaReportes.vacia()) {
            cout << "  No hay reportes de trafico registrados en memoria.\n";
            return;
        }

        ColaGenerica<ReporteTrafico> temp = colaReportes;
        while (!temp.vacia()) {
            ReporteTrafico rep = temp.desencolar();
            rep.mostrar();
            cout << "-------------------------------------\n";
        }
    }

    ColaGenerica<ReporteTrafico>& getCola() {
        return colaReportes;
    }

    const ColaGenerica<ReporteTrafico>& getCola() const {
        return colaReportes;
    }
};

#endif