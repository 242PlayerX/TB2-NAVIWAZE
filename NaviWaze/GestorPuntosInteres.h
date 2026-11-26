#ifndef GESTOR_PUNTOS_INTERES_H
#define GESTOR_PUNTOS_INTERES_H

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

#include "PuntoInteres.h"
#include "ListaPuntosInteres.h"
#include "FuncionesConsola.h"

using namespace std;

class GestorPuntosInteres {
private:
    ListaPuntosInteres lista;

    // Metodo recursivo para buscar por distrito
    void buscarDistritoRecursivo(
        int posicion,
        const string& distrito,
        bool& encontrado
    ) {
        if (posicion >= lista.getCantidad()) {
            return;
        }

        PuntoInteres p = lista.obtener(posicion);

        if (p.getDistrito() == distrito) {
            p.mostrar();
            encontrado = true;
        }

        buscarDistritoRecursivo(
            posicion + 1,
            distrito,
            encontrado
        );
    }

public:

    GestorPuntosInteres() {
        cargarDesdeArchivo("PuntosInteres.txt");

        if (lista.getCantidad() == 0) {
            cargarDatosIniciales();
            guardarEnArchivo();
        }
    }

    void cargarDatosIniciales() {

        lista.insertar(
            PuntoInteres(
                1,
                "Larcomar",
                "Miraflores",
                "Turismo"
            )
        );

        lista.insertar(
            PuntoInteres(
                2,
                "Parque Kennedy",
                "Miraflores",
                "Turismo"
            )
        );

        lista.insertar(
            PuntoInteres(
                3,
                "Jockey Plaza",
                "Surco",
                "Comercio"
            )
        );

        lista.insertar(
            PuntoInteres(
                4,
                "Parque de la Reserva",
                "Cercado de Lima",
                "Turismo"
            )
        );

        lista.insertar(
            PuntoInteres(
                5,
                "UPC Monterrico",
                "Surco",
                "Educacion"
            )
        );

        lista.insertar(
            PuntoInteres(
                6,
                "Real Plaza Salaverry",
                "Jesus Maria",
                "Comercio"
            )
        );

        lista.insertar(
            PuntoInteres(
                7,
                "Hospital Rebagliati",
                "Jesus Maria",
                "Salud"
            )
        );
    }

    void cargarDesdeArchivo(const string& nombreArchivo) {

        ifstream archivo(nombreArchivo);

        if (!archivo.is_open()) {
            return;
        }

        lista.limpiar();

        int id;
        string nombre;
        string distrito;
        string categoria;

        while (
            archivo >> id
            >> quoted(nombre)
            >> quoted(distrito)
            >> quoted(categoria)
            ) {

            lista.insertar(
                PuntoInteres(
                    id,
                    nombre,
                    distrito,
                    categoria
                )
            );
        }

        archivo.close();
    }

    void guardarEnArchivo() {

        ofstream archivo("PuntosInteres.txt");

        if (!archivo.is_open()) {
            return;
        }

        for (int i = 0; i < lista.getCantidad(); i++) {

            PuntoInteres p = lista.obtener(i);

            archivo
                << p.getId() << " "
                << quoted(p.getNombre()) << " "
                << quoted(p.getDistrito()) << " "
                << quoted(p.getCategoria())
                << "\n";
        }

        archivo.close();
    }

    int nuevoId() const {

        int mayor = 0;

        for (int i = 0; i < lista.getCantidad(); i++) {

            PuntoInteres p = lista.obtener(i);

            if (p.getId() > mayor) {
                mayor = p.getId();
            }
        }

        return mayor + 1;
    }

    void registrarPunto() {

        string nombre;
        string distrito;
        string categoria;

        FuncionesConsola::limpiar();

        cout << "       .-----------------------------------.\n";
        cout << "       |       REGISTRAR PUNTO INTERES     |\n";
        cout << "       '-----------------------------------'\n\n";

        cout << "  Nombre: ";
        cin >> ws;
        getline(cin, nombre);

        cout << "  Distrito: ";
        getline(cin, distrito);

        cout << "  Categoria: ";
        getline(cin, categoria);

        int id = nuevoId();

        lista.insertar(
            PuntoInteres(
                id,
                nombre,
                distrito,
                categoria
            )
        );

        guardarEnArchivo();

        cout << "\n  [OK] Punto registrado correctamente.\n";
        cout << "  ID asignado: " << id << "\n";

        FuncionesConsola::pausa();
    }

    void mostrarTodos() {

        FuncionesConsola::limpiar();

        cout << "       .-----------------------------------.\n";
        cout << "       |          PUNTOS DE INTERES        |\n";
        cout << "       '-----------------------------------'\n";

        if (lista.getCantidad() == 0) {

            cout << "\n  No hay puntos registrados.\n";
        }
        else {

            cout << "\n";

            for (int i = 0; i < lista.getCantidad(); i++) {

                cout << "  -----------------------------------------\n";

                PuntoInteres p = lista.obtener(i);

                p.mostrar();
            }

            cout << "  -----------------------------------------\n";
        }

        FuncionesConsola::pausa();
    }

    void buscarDistrito() {

        string distrito;
        bool encontrado = false;

        FuncionesConsola::limpiar();

        cout << "       .-----------------------------------.\n";
        cout << "       |       BUSCAR POR DISTRITO         |\n";
        cout << "       '-----------------------------------'\n\n";

        cout << "  Distrito: ";
        cin >> ws;
        getline(cin, distrito);

        // LLAMADA AL METODO RECURSIVO
        buscarDistritoRecursivo(
            0,
            distrito,
            encontrado
        );

        if (!encontrado) {
            cout << "\n  No se encontraron puntos en ese distrito.\n";
        }

        FuncionesConsola::pausa();
    }

    void buscarCategoria() {

        string categoria;
        bool encontrado = false;

        FuncionesConsola::limpiar();

        cout << "       .-----------------------------------.\n";
        cout << "       |       BUSCAR POR CATEGORIA        |\n";
        cout << "       '-----------------------------------'\n\n";

        cout << "  Categoria: ";
        cin >> ws;
        getline(cin, categoria);

        for (int i = 0; i < lista.getCantidad(); i++) {

            PuntoInteres p = lista.obtener(i);

            if (p.getCategoria() == categoria) {

                p.mostrar();

                encontrado = true;
            }
        }

        if (!encontrado) {
            cout << "\n  No se encontraron puntos de esa categoria.\n";
        }

        FuncionesConsola::pausa();
    }

    void menu() {

        int opcion;

        do {

            FuncionesConsola::limpiar();

            cout << "       .-----------------------------------.\n";
            cout << "       |            [ O  -  o ]            |\n";
            cout << "       |-----------------------------------|\n";
            cout << "       | 10:45 AM              [|||  ] 85% |\n";
            cout << "       |-----------------------------------|\n";
            cout << "       |        PUNTOS DE INTERES          |\n";
            cout << "       |===================================|\n";
            cout << "       |                                   |\n";
            cout << "       |  1. Registrar punto               |\n";
            cout << "       |  2. Mostrar todos                 |\n";
            cout << "       |  3. Buscar por distrito           |\n";
            cout << "       |  4. Buscar por categoria          |\n";
            cout << "       |  0. Volver                        |\n";
            cout << "       |                                   |\n";
            cout << "       '-----------------------------------'\n";

            cout << "\n       > Seleccione una opcion: ";

            cin >> opcion;

            switch (opcion) {

            case 1:
                registrarPunto();
                break;

            case 2:
                mostrarTodos();
                break;

            case 3:
                buscarDistrito();
                break;

            case 4:
                buscarCategoria();
                break;

            case 0:
                break;

            default:
                cout << "\n  Opcion no valida.\n";
                FuncionesConsola::pausa();
                break;
            }

        } while (opcion != 0);
    }
};

#endif