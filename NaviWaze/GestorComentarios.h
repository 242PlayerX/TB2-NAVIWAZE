#ifndef GESTOR_COMENTARIOS_H
#define GESTOR_COMENTARIOS_H

#include <iostream>
#include <string>
#include "GestorReportes.h"

using namespace std;

class GestorComentarios {
public:
    void agregarComentarioAReporte(GestorReportes& gestorReportes, int idBuscado, string nombreUsuario, string textoComentario) {
        if (gestorReportes.getCola().vacia()) {
            cout << "\n  [!] No hay reportes registrados.\n";
            return;
        }

        Nodo<ReporteTrafico>* aux = gestorReportes.getCola().getFrente();
        bool encontrado = false;

        while (aux != nullptr) {
            
            if (aux->getDato().idReporte == idBuscado) {

                string comentarioFormateado = nombreUsuario + ": " + textoComentario;
                aux->getDatoRef().agregarComentario(comentarioFormateado);
                cout << "\n  [OK] Comentario agregado al reporte #" << idBuscado << ".\n";
                encontrado = true;
                break;

            }
            aux = aux->getSiguiente();
        }

        if (!encontrado) {
            cout << "\n  [!] No se encontro el reporte con ID: " << idBuscado << "\n";
        }
    }
};

#endif