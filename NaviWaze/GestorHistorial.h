#ifndef GESTOR_HISTORIAL_H
#define GESTOR_HISTORIAL_H

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>
#include "RegistroHistorial.h"
#include "FiltroHistorial.h"
#include "GestorReportes.h"
#include "TablaHash.h"

using namespace std;

class GestorHistorial {
private:
    FiltroHistorial filtroActual;
    TablaHash<RegistroHistorial> tablaHistorial; 

public:
    GestorHistorial(int capacidadHash = 31) : tablaHistorial(capacidadHash) {
        this->filtroActual = FiltroHistorial();
    }

    FiltroHistorial getFiltroActual() const { return this->filtroActual; }
    void setFiltroActual(FiltroHistorial filtro) { this->filtroActual = filtro; }

    void registrarEvento(const RegistroHistorial& reg) {
        tablaHistorial.insertar(reg.getIdHistorial(), reg);
    }

    void buscarHistorialPorId(int idBuscado) {
        RegistroHistorial* encontrado = tablaHistorial.obtener(idBuscado);
        if (encontrado != nullptr) {
            cout << "\n  [Registro Encontrado en Hash Table - O(1)]\n";
            encontrado->mostrarLog();
        }
        else {
            cout << "\n  [!] No existe un registro con ID #" << idBuscado << " en la Tabla Hash.\n";
        }
    }

    void mostrarHistorialFiltrado(string criterio, string valor) {
        filtroActual.setCriterio(criterio);
        filtroActual.setValorFiltro(valor);

        auto predicado = filtroActual.obtenerPredicadoLambda();
        vector<RegistroHistorial> filtrados = tablaHistorial.filtrarConLambda(predicado);

        cout << "\n=== HISTORIAL FILTRADO (" << criterio << ": " << valor << ") ===\n";
        if (filtrados.empty()) {
            cout << "  No se encontraron coincidencias.\n";
        }
        else {
            for (const auto& reg : filtrados) {
                reg.mostrarLog();
            }
        }
    }

    void mostrarEstadoHash() const {
        tablaHistorial.mostrarEstadoTabla([](const RegistroHistorial& r) {
            cout << "ID #" << r.getIdHistorial() << " (" << r.getAccion() << " - " << r.getDetalle() << ")\n";
            });
    }

    TablaHash<RegistroHistorial>& getTablaHash() {
        return tablaHistorial;
    }

    void cargarYMostrarReportesDesdeArchivo(string nombreArchivo = "Reportes.txt") const {
        cout << "=======================================================\n";
        cout << "                HISTORIAL DE REPORTES                   \n";
        cout << "=======================================================\n\n";

        ifstream archivo(nombreArchivo);
        if (!archivo.is_open()) {
            cout << "  [!] Aun no existen reportes registrados en " << nombreArchivo << "\n\n";
            return;
        }

        int id;
        string tipo, zona, gravedad, usuario, comentario;
        bool hayDatos = false;

        cout << " +----+----------------------+------------------+----------+---------+------------------------+\n";
        cout << " | ID | Tipo                 | Zona             | Gravedad | Usuario | Comentario             |\n";
        cout << " +----+----------------------+------------------+----------+---------+------------------------+\n";

        while (archivo >> id >> quoted(tipo) >> quoted(zona) >> quoted(gravedad) >> quoted(usuario) >> quoted(comentario)) {
            hayDatos = true;
            cout << " | " << setw(2) << id
                << " | " << setw(20) << left << tipo
                << " | " << setw(16) << left << zona
                << " | " << setw(8) << left << gravedad
                << " | " << setw(7) << left << usuario
                << " | " << setw(22) << left << comentario << " |\n";
        }

        cout << " +----+----------------------+------------------+----------+---------+------------------------+\n";
        if (!hayDatos) {
            cout << "  (El archivo " << nombreArchivo << " se encuentra vacio)\n";
        }
        archivo.close();
    }

    void mostrarHistorialTrafico(const GestorReportes& gestorReportes) const {
        cargarYMostrarReportesDesdeArchivo("Reportes.txt");
    }
};

#endif