#ifndef GESTOR_RUTAS_ALTERNATIVAS_H
#define GESTOR_RUTAS_ALTERNATIVAS_H

#include <iostream>
#include <iomanip>
#include <string>

#include "RutaAlternativa.h"
#include "GestorRutas.h"
#include "FuncionesConsola.h"

using namespace std;

class GestorRutasAlternativas {
private:

    double calcularDistancia(Ruta r1, Ruta r2) {

        return r1.getDistancia() + r2.getDistancia();
    }

    // INSERTION SORT
    void ordenarInsercion(
        RutaAlternativa rutas[],
        int cantidad
    ) {

        for (int i = 1; i < cantidad; i++) {

            RutaAlternativa actual = rutas[i];

            int j = i - 1;

            while (
                j >= 0 &&
                rutas[j].getDistancia() > actual.getDistancia()
                ) {

                rutas[j + 1] = rutas[j];

                j--;
            }

            rutas[j + 1] = actual;
        }
    }

    // SHELL SORT
    void ordenarShell(
        RutaAlternativa rutas[],
        int cantidad
    ) {

        for (int intervalo = cantidad / 2;
            intervalo > 0;
            intervalo /= 2) {

            for (int i = intervalo; i < cantidad; i++) {

                RutaAlternativa temporal = rutas[i];

                int j = i;

                while (
                    j >= intervalo &&
                    rutas[j - intervalo].getDistancia()
            > temporal.getDistancia()
                    ) {

                    rutas[j] = rutas[j - intervalo];

                    j -= intervalo;
                }

                rutas[j] = temporal;
            }
        }
    }

public:

    void mostrarAlternativas(
        GestorRutas& gestor,
        string origen,
        string destino
    ) {

        RutaAlternativa alternativas[100];

        int cantidad = 0;

        int total = gestor.getCantidadRutas();

        // Buscar rutas de dos tramos
        for (int i = 0; i < total; i++) {

            Ruta primera = gestor.getRuta(i);

            if (primera.getOrigen() != origen) {
                continue;
            }

            for (int j = 0; j < total; j++) {

                Ruta segunda = gestor.getRuta(j);

                if (
                    segunda.getOrigen() == primera.getDestino() &&
                    segunda.getDestino() == destino
                    ) {

                    if (cantidad < 100) {

                        alternativas[cantidad] =
                            RutaAlternativa(
                                origen,
                                primera.getDestino(),
                                destino,
                                calcularDistancia(
                                    primera,
                                    segunda
                                )
                            );

                        cantidad++;
                    }
                }
            }
        }

        cout << "\n";
        cout << "==============================================\n";
        cout << "              RUTAS ENCONTRADAS\n";
        cout << "==============================================\n";

        cout << "\nORIGEN : " << origen;
        cout << "\nDESTINO: " << destino << "\n";

        cout << "\n----------------------------------------------\n";

        if (cantidad == 0) {

            cout << "\nNo se encontraron rutas alternativas.\n";

            return;
        }

        /*
         * Se aplican los algoritmos de ordenamiento
         * solicitados en el proyecto.
         *
         * ShellSort organiza primero las alternativas.
         * Luego Insercion Directa deja el resultado
         * finalmente ordenado de menor a mayor distancia.
         */

        ordenarShell(
            alternativas,
            cantidad
        );

        ordenarInsercion(
            alternativas,
            cantidad
        );

        cout << "\n";

        for (int i = 0; i < cantidad; i++) {

            cout << "[" << i + 1 << "] "
                << alternativas[i].getOrigen()
                << " -> "
                << alternativas[i].getIntermedio()
                << " -> "
                << alternativas[i].getDestino()
                << " | "
                << fixed
                << setprecision(2)
                << alternativas[i].getDistancia()
                << " km\n";
        }

        cout << "\n----------------------------------------------\n";
    }

    void menu(GestorRutas& gestor) {

        string origen;
        string destino;

        int opcion;

        FuncionesConsola::limpiar();

        // CELULAR
        cout << "       .-----------------------------------.\n";
        cout << "       |            [ O  -  o ]            |\n";
        cout << "       |-----------------------------------|\n";
        cout << "       | 10:45 AM              [|||  ] 85% |\n";
        cout << "       |-----------------------------------|\n";
        cout << "       |          RUTAS ALTERNATIVAS       |\n";
        cout << "       |===================================|\n";
        cout << "       |                                   |\n";
        cout << "       |  1. Buscar ruta alternativa       |\n";
        cout << "       |  0. Volver al menu principal      |\n";
        cout << "       |                                   |\n";
        cout << "       |              ______               |\n";
        cout << "       |          .--'      \\\\__           |\n";
        cout << "       |          |--____---_--|           |\n";
        cout << "       |          `-(O)----(O)-'           |\n";
        cout << "       |-----------------------------------|\n";
        cout << "       |             (  ||  )              |\n";
        cout << "       '-----------------------------------'\n";

        cout << "\n> Seleccione una opcion: ";

        cin >> opcion;

        if (opcion == 0) {
            return;
        }

        if (opcion == 1) {

            cout << "\n> Origen: ";

            cin >> ws;

            getline(cin, origen);

            cout << "> Destino: ";

            getline(cin, destino);

            mostrarAlternativas(
                gestor,
                origen,
                destino
            );

            FuncionesConsola::pausa();
        }
    }
};

#endif