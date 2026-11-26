#ifndef REPORTE_TRAFICO_H
#define REPORTE_TRAFICO_H

#include <iostream>
#include <string>

using namespace std;

class ReporteTrafico {
public:
    int idReporte;
    string tipoReporte;
    string zona;
    string gravedad;
    string idUsuario;
    string comentarios[10];
    int cantComentarios;


    ReporteTrafico() {
        idReporte = 0;
        tipoReporte = "";
        zona = "";
        gravedad = "";
        idUsuario = "";
        cantComentarios = 0;
    }

    ReporteTrafico(int id, string tipo, string z, string grav, string idUser) {
        idReporte = id;
        tipoReporte = tipo;
        zona = z;
        gravedad = grav;
        idUsuario = idUser;
        cantComentarios = 0;
    }

    void agregarComentario(string c) {
        if (cantComentarios < 10) {
            comentarios[cantComentarios++] = c;
        }
    }

    void mostrar() {
        cout << "  [ Reporte #" << idReporte << " ]\n";
        cout << "  - Tipo: " << tipoReporte << "\n";
        cout << "  - Zona: " << zona << "\n";
        cout << "  - Gravedad: " << gravedad << "/5\n";
        cout << "  - ID Usuario: " << idUsuario << "\n";
        cout << "  - Comentarios:\n";
        if (cantComentarios == 0) {
            cout << "    (Sin comentarios)\n";
        }
        else {
            for (int i = 0; i < cantComentarios; i++) {
                cout << "    * " << comentarios[i] << "\n";
            }
        }
    }
};

#endif