#include "pch.h"
#include <iostream>

#include "GestorNavegacion.h"
#include "FuncionesConsola.h"

using namespace std;

int main() {

    GestorNavegacion gestorNav;

    int opcion = 0;

    do {

        FuncionesConsola::limpiar();

        cout << "       .-----------------------------------.\n";
        cout << "       |            [ O  -  o ]            |\n";
        cout << "       |-----------------------------------|\n";
        cout << "       | 10:45 AM              [|||  ] 85% |\n";
        cout << "       |-----------------------------------|\n";
        cout << "       |            NAVIWAZE APP           |\n";
        cout << "       |===================================|\n";
        cout << "       |                                   |\n";
        cout << "       |  1. Reportes de trafico           |\n";
        cout << "       |  2. Rutas alternativas            |\n";
        cout << "       |  3. Puntos de interes             |\n";
        cout << "       |  4. Ordenar rutas por tiempo      |\n";
        cout << "       |  5. Busqueda de rutas             |\n";
        cout << "       |  6. Historial de trafico          |\n";
        cout << "       |  7. Mapa GPS y ruta optima        |\n";
        cout << "       |  8. Directorio rapido (AVL)       |\n";
        cout << "       |  9. Simulacion y filtros de rutas |\n";
        cout << "       |  0. Salir                         |\n";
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

        switch (opcion) {

        case 1:

            gestorNav.subMenuReportes();

            break;

        case 2:

            gestorNav.rutasAlternativasMenu();

            break;

        case 3:

            gestorNav.puntosInteresMenu();

            break;

        case 4:

            gestorNav.ordenarRutasPorTiempoMenu();

            break;

        case 5:

            gestorNav.buscarRutaMenu();

            break;

        case 6:

            gestorNav.verHistorialTraficoMenu();

            break;

        case 7:

            gestorNav.menuRedVialGrafo();

            break;

        case 8:

            gestorNav.menuArbolesAVL();

            break;

        case 9:

            gestorNav.menuOrdenamientoAvanzadoYDataset();

            break;

        case 0:

            cout << "\n  Saliendo del sistema NaviWaze...\n";

            break;

        default:

            cout << "\n  Opcion no valida.\n";

            FuncionesConsola::pausa();

            break;
        }

    } while (opcion != 0);

    return 0;
}