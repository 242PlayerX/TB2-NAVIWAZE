#ifndef GESTOR_NAVEGACION_H
#define GESTOR_NAVEGACION_H

#include <iostream>
#include <string>

#include "GestorReportes.h"
#include "GestorComentarios.h"
#include "GestorRutas.h"
#include "GestorUsuarios.h"
#include "GestorOrdenamiento.h"
#include "FuncionesConsola.h"

#include "GestorPuntosInteres.h"
#include "GestorRutasAlternativas.h"

using namespace std;

class GestorNavegacion {
private:
    GestorReportes gReportes;
    GestorComentarios gComentarios;
    GestorRutas gRutas;
    GestorUsuarios gUsuarios;
    GestorOrdenamiento gOrdenamiento;

    GestorPuntosInteres gPuntosInteres;
    GestorRutasAlternativas gRutasAlternativas;

public:

    GestorNavegacion() {

        gRutas.cargarDesdeArchivo("Rutas.txt");

        if (gRutas.getCantidadRutas() == 0) {
            gRutas.cargarDesdeArchivo("Rutas.txt");
        }
    }

    void subMenuReportes() {

        int opcion = 0;

        do {

            FuncionesConsola::limpiar();

            cout << "       .-----------------------------------.\n";
            cout << "       |            [ O  -  o ]            |\n";
            cout << "       |-----------------------------------|\n";
            cout << "       | 10:45 AM              [|||  ] 85% |\n";
            cout << "       |-----------------------------------|\n";
            cout << "       |        REPORTES DE TRAFICO        |\n";
            cout << "       |===================================|\n";
            cout << "       |                                   |\n";
            cout << "       |  1. Registrar reporte             |\n";
            cout << "       |  2. Ver reportes activos          |\n";
            cout << "       |  3. Agregar comentario            |\n";
            cout << "       |  0. Volver al menu                |\n";
            cout << "       |                                   |\n";
            cout << "       |               ______              |\n";
            cout << "       |           .--'     \\\\__           |\n";
            cout << "       |           |--____---_--|          |\n";
            cout << "       |           `-(O)----(O)-'          |\n";
            cout << "       |-----------------------------------|\n";
            cout << "       |              (  ||  )             |\n";
            cout << "       '-----------------------------------'\n";

            cout << "\n       > Seleccione una opcion: ";

            cin >> opcion;

            if (opcion == 1) {

                string tipo, zona, com;
                int gravedad;

                Usuario usuarioActivo =
                    gUsuarios.obtenerUsuarioAleatorio();

                cout << "\n  --- NUEVO REPORTE ---\n";

                cout << "  Usuario activo: "
                    << usuarioActivo.getNombre()
                    << " (ID: "
                    << usuarioActivo.getId()
                    << ")\n";

                cout << "  Tipo (Accidente/Obras/Congestion): ";
                cin >> tipo;

                cout << "  Zona: ";
                cin.ignore();
                getline(cin, zona);

                cout << "  Gravedad (1 al 5): ";
                cin >> gravedad;

                cout << "  Comentario inicial: ";
                cin.ignore();
                getline(cin, com);

                gReportes.agregarReporte(
                    tipo,
                    zona,
                    gravedad,
                    usuarioActivo.getId(),
                    com
                );

                FuncionesConsola::pausa();
            }
            else if (opcion == 2) {

                gReportes.listarReportes();

                FuncionesConsola::pausa();
            }
            else if (opcion == 3) {

                int idRep;
                string com;

                Usuario usuarioActivo =
                    gUsuarios.obtenerUsuarioAleatorio();

                cout << "\n  --- AGREGAR COMENTARIO ---\n";

                cout << "  Usuario activo: "
                    << usuarioActivo.getNombre()
                    << "\n";

                cout << "  Ingrese el ID del reporte: ";
                cin >> idRep;

                cout << "  Comentario: ";
                cin.ignore();
                getline(cin, com);

                gComentarios.agregarComentarioAReporte(
                    gReportes,
                    idRep,
                    usuarioActivo.getNombre(),
                    com
                );

                FuncionesConsola::pausa();
            }

        } while (opcion != 0);
    }

    void buscarRutaMenu(string origen, string destino) {

        gRutas.buscarRuta(
            origen,
            destino,
            0
        );
    }

    void buscarRutaMenu() {

        string origen;
        string destino;

        cout << "\n  --- BUSQUEDA DE RUTAS ---\n";

        cout << "  Distrito de Origen: ";
        cin >> ws;
        getline(cin, origen);

        cout << "  Distrito de Destino: ";
        getline(cin, destino);

        buscarRutaMenu(
            origen,
            destino
        );

        FuncionesConsola::pausa();
    }

    void ordenarRutasPorTiempoMenu() {

        FuncionesConsola::limpiar();

        cout << "\n  --- RUTAS ORDENADAS POR TIEMPO ESTIMADO ---\n\n";

        gOrdenamiento.ordenarRutasPorTiempo(
            gRutas
        );

        FuncionesConsola::pausa();
    }

    void verHistorialTraficoMenu() {

        FuncionesConsola::limpiar();

        cout << "\n  --- HISTORIAL DE TRAFICO ---\n\n";

        gReportes.listarReportes();

        FuncionesConsola::pausa();
    }

    // ==========================================
    // MI MODULO: RUTAS ALTERNATIVAS
    // ==========================================

    void rutasAlternativasMenu() {

        gRutasAlternativas.menu(
            gRutas
        );
    }

    // ==========================================
    // MI MODULO: PUNTOS DE INTERES
    // ==========================================

    void puntosInteresMenu() {

        gPuntosInteres.menu();
    }
};

#endif