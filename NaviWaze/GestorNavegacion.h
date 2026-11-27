#ifndef GESTOR_NAVEGACION_H
#define GESTOR_NAVEGACION_H

#include <iostream>
#include <string>
#include <vector>

#include "GestorReportes.h"
#include "GestorComentarios.h"
#include "GestorRutas.h"
#include "GestorUsuarios.h"
#include "GestorOrdenamiento.h"
#include "GestorHistorial.h"
#include "FuncionesConsola.h"
#include "GestorPuntosInteres.h"
#include "GestorRutasAlternativas.h"

#include "AVL.h"
#include "CGrafo.h"
#include "OrdenamientoAvanzado.h"
#include "BusquedaBinaria.h"
#include "GeneradorDataset.h"

using namespace std;

class GestorNavegacion {
private:
    GestorReportes gReportes;
    GestorComentarios gComentarios;
    GestorRutas gRutas;
    GestorUsuarios gUsuarios;
    GestorOrdenamiento gOrdenamiento;
    GestorHistorial gHistorial;

    GestorPuntosInteres gPuntosInteres;
    GestorRutasAlternativas gRutasAlternativas;

    AVL<PuntoInteres*>* avlPois;
    AVL<Ruta*>* avlRutas;
    CGrafo<string>* mapaVial;

    vector<PuntoInteres*> datasetPois;
    vector<Ruta*> datasetRutas;
    vector<ReporteTrafico*> datasetReportes;
    int contadorLogs;

    void limpiarDatasetMemoria() {
        avlPois->vaciar();
        avlRutas->vaciar();
        for (int i = 0; i < (int)datasetPois.size(); i++) delete datasetPois[i];
        for (int i = 0; i < (int)datasetRutas.size(); i++) delete datasetRutas[i];
        for (int i = 0; i < (int)datasetReportes.size(); i++) delete datasetReportes[i];
        datasetPois.clear();
        datasetRutas.clear();
        datasetReportes.clear();
    }

    void sincronizarEstructurasConArchivos() {
        limpiarDatasetMemoria();
        for (int i = 0; i < gRutas.getCantidadRutas(); i++) {
            Ruta r = gRutas.getRuta(i);
            Ruta* ptr = new Ruta(r.getIdRuta(), r.getOrigen(), r.getDestino(), r.getDistancia());
            datasetRutas.push_back(ptr);
            avlRutas->insertar(ptr);
        }
        datasetPois = GeneradorDataset::generarPuntosInteres(15);
        for (int i = 0; i < (int)datasetPois.size(); i++) {
            avlPois->insertar(datasetPois[i]);
        }
    }

public:

    GestorNavegacion() : gHistorial(31), contadorLogs(1) {
        GeneradorDataset::inicializarSemilla();

        avlPois = new AVL<PuntoInteres*>(
            [](PuntoInteres* a, PuntoInteres* b) { return a->getId() < b->getId(); }
        );
        avlPois->avisarRotaciones([](PuntoInteres* p) { return "POI#" + to_string(p->getId()); });

        avlRutas = new AVL<Ruta*>(
            [](Ruta* a, Ruta* b) {
                if (a->getDistancia() != b->getDistancia())
                    return a->getDistancia() < b->getDistancia();
                return a->getIdRuta() < b->getIdRuta();
            }
        );
        avlRutas->avisarRotaciones([](Ruta* r) { return "Ruta#" + to_string(r->getIdRuta()); });

        mapaVial = GeneradorDataset::generarRedVialLima();

        gRutas.cargarDesdeArchivo("Rutas.txt");
        if (gRutas.getCantidadRutas() == 0) {
            gRutas.cargarDesdeArchivo("rutas.txt");
        }
        sincronizarEstructurasConArchivos();
    }

    ~GestorNavegacion() {
        limpiarDatasetMemoria();
        delete avlPois;
        delete avlRutas;
        delete mapaVial;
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

                gHistorial.registrarEvento(RegistroHistorial(contadorLogs++, "Reporte", tipo + " en " + zona, "10:50"));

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

                gHistorial.registrarEvento(RegistroHistorial(contadorLogs++, "Comentario", "Reporte #" + to_string(idRep), "10:52"));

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
        gHistorial.registrarEvento(RegistroHistorial(contadorLogs++, "Consulta", origen + " -> " + destino, "10:55"));
    }

    void buscarRutaMenu() {

        int opcion = -1;

        do {

            FuncionesConsola::limpiar();

            cout << "       .-----------------------------------.\n";
            cout << "       |            [ O  -  o ]            |\n";
            cout << "       |-----------------------------------|\n";
            cout << "       | 10:45 AM              [|||  ] 85% |\n";
            cout << "       |-----------------------------------|\n";
            cout << "       |         BUSQUEDA DE RUTAS         |\n";
            cout << "       |===================================|\n";
            cout << "       |                                   |\n";
            cout << "       |  1. Buscar ruta directa           |\n";
            cout << "       |  0. Volver al menu principal      |\n";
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

                string origen;
                string destino;

                cout << "\n  Distrito de Origen: ";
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

        } while (opcion != 0);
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
        int opcion = -1;
        do {
            FuncionesConsola::limpiar();
            cout << "       .-----------------------------------.\n";
            cout << "       |            [ O  -  o ]            |\n";
            cout << "       |-----------------------------------|\n";
            cout << "       | 10:45 AM              [|||  ] 85% |\n";
            cout << "       |-----------------------------------|\n";
            cout << "       |     HISTORIAL Y TABLA HASH O(1)   |\n";
            cout << "       |===================================|\n";
            cout << "       |                                   |\n";
            cout << "       |  1. Ver historial de reportes TXT |\n";
            cout << "       |  2. Buscar evento por ID (Hash)   |\n";
            cout << "       |  3. Filtrar historial (Lambda)    |\n";
            cout << "       |  4. Ver estado Tabla Hash (Slots) |\n";
            cout << "       |  0. Volver                        |\n";
            cout << "       |                                   |\n";
            cout << "       '-----------------------------------'\n";

            cout << "\n       > Seleccione una opcion: ";
            cin >> opcion;

            if (opcion == 1) {
                gHistorial.mostrarHistorialTrafico(gReportes);
                FuncionesConsola::pausa();
            }
            else if (opcion == 2) {
                int id;
                cout << "\n  Ingrese ID de evento historial: ";
                cin >> id;
                gHistorial.buscarHistorialPorId(id);
                FuncionesConsola::pausa();
            }
            else if (opcion == 3) {
                string crit, val;
                cout << "\n  Criterio (Todos / Accion / Detalle): ";
                cin >> crit;
                if (crit != "Todos") {
                    cout << "  Valor a buscar: ";
                    cin >> ws;
                    getline(cin, val);
                }
                gHistorial.mostrarHistorialFiltrado(crit, val);
                FuncionesConsola::pausa();
            }
            else if (opcion == 4) {
                gHistorial.mostrarEstadoHash();
                FuncionesConsola::pausa();
            }
        } while (opcion != 0);
    }

    void rutasAlternativasMenu() {

        gRutasAlternativas.menu(
            gRutas
        );
    }

    void puntosInteresMenu() {

        gPuntosInteres.menu();
    }

    void menuRedVialGrafo() {
        int opcion = -1;
        do {
            FuncionesConsola::limpiar();
            cout << "       .-----------------------------------.\n";
            cout << "       |            [ O  -  o ]            |\n";
            cout << "       |-----------------------------------|\n";
            cout << "       | 10:45 AM              [|||  ] 85% |\n";
            cout << "       |-----------------------------------|\n";
            cout << "       |      MAPA GPS Y RUTAS OPTIMAS     |\n";
            cout << "       |===================================|\n";
            cout << "       |                                   |\n";
            cout << "       |  1. Ver conexiones y distancias   |\n";
            cout << "       |  2. Explorar zonas cercanas (BFS) |\n";
            cout << "       |  3. Explorar corredores (DFS)     |\n";
            cout << "       |  4. Calcular ruta mas rapida (GPS)|\n";
            cout << "       |  5. Verificar conexion distritos  |\n";
            cout << "       |  0. Volver                        |\n";
            cout << "       |                                   |\n";
            cout << "       '-----------------------------------'\n\n";

            for (int i = 0; i < mapaVial->cantidadVertice(); i++) {
                cout << "  [" << i << "] " << mapaVial->obtenerVertice(i);
                if ((i + 1) % 3 == 0) cout << "\n";
            }

            cout << "\n\n       > Seleccione una opcion: ";
            cin >> opcion;

            int maxV = mapaVial->cantidadVertice() - 1;

            if (opcion == 1) {
                cout << "\n";
                mapaVial->mostrar(true);
                FuncionesConsola::pausa();
            }
            else if (opcion == 2) {
                int ini;
                cout << "\n  Distrito de inicio (0-" << maxV << "): ";
                cin >> ini;
                if (ini < 0 || ini > maxV) cout << "  Numero invalido.\n";
                else mapaVial->bfs(ini);
                FuncionesConsola::pausa();
            }
            else if (opcion == 3) {
                int ini;
                cout << "\n  Distrito de inicio (0-" << maxV << "): ";
                cin >> ini;
                if (ini < 0 || ini > maxV) cout << "  Numero invalido.\n";
                else mapaVial->dfs(ini);
                FuncionesConsola::pausa();
            }
            else if (opcion == 4) {
                int ori, des;
                cout << "\n  Origen (0-" << maxV << "): ";
                cin >> ori;
                cout << "  Destino (0-" << maxV << "): ";
                cin >> des;
                if (ori < 0 || ori > maxV || des < 0 || des > maxV) {
                    cout << "  Numero invalido.\n";
                }
                else {
                    cout << "\n";
                    mapaVial->dijkstra(ori, des);
                    gHistorial.registrarEvento(RegistroHistorial(contadorLogs++, "GPS", mapaVial->obtenerVertice(ori) + " -> " + mapaVial->obtenerVertice(des), "11:00"));
                }
                FuncionesConsola::pausa();
            }
            else if (opcion == 5) {
                int ori, des;
                cout << "\n  Origen (0-" << maxV << "): ";
                cin >> ori;
                cout << "  Destino (0-" << maxV << "): ";
                cin >> des;
                if (ori >= 0 && ori <= maxV && des >= 0 && des <= maxV) {
                    cout << "\n  Existe conexion: " << (mapaVial->existeCamino(ori, des) ? "SI" : "NO")
                        << " | Total de vias: " << mapaVial->totalArcos() << "\n";
                }
                else {
                    cout << "  Numero invalido.\n";
                }
                FuncionesConsola::pausa();
            }
        } while (opcion != 0);
    }

    void menuArbolesAVL() {
        int opcion = -1;
        do {
            FuncionesConsola::limpiar();
            cout << "       .-----------------------------------.\n";
            cout << "       |            [ O  -  o ]            |\n";
            cout << "       |-----------------------------------|\n";
            cout << "       | 10:45 AM              [|||  ] 85% |\n";
            cout << "       |-----------------------------------|\n";
            cout << "       |      DIRECTORIO RAPIDO (AVL)      |\n";
            cout << "       |===================================|\n";
            cout << "       |                                   |\n";
            cout << "       |  1. Ver arbol de lugares (AVL)    |\n";
            cout << "       |  2. Ver arbol de rutas (AVL)      |\n";
            cout << "       |  3. Buscar lugar por ID           |\n";
            cout << "       |  4. Filtrar lugares por categoria |\n";
            cout << "       |  5. Ver ruta mas corta y mas larga|\n";
            cout << "       |  0. Volver                        |\n";
            cout << "       |                                   |\n";
            cout << "       '-----------------------------------'\n";

            cout << "\n       > Seleccione una opcion: ";
            cin >> opcion;

            if (opcion == 1) {
                cout << "\n  Altura: " << avlPois->altura() << " | Nodos: " << avlPois->cantidad() << "\n\n";
                avlPois->dibujar([](PuntoInteres* p) {
                    return "POI#" + to_string(p->getId()) + " [" + p->getCategoria() + "]";
                    });
                FuncionesConsola::pausa();
            }
            else if (opcion == 2) {
                cout << "\n  Altura: " << avlRutas->altura() << " | Nodos: " << avlRutas->cantidad() << "\n\n";
                avlRutas->dibujar([](Ruta* r) {
                    return "R#" + to_string(r->getIdRuta()) + " [" + to_string((int)r->getDistancia()) + "km]";
                    });
                FuncionesConsola::pausa();
            }
            else if (opcion == 3) {
                int id;
                cout << "\n  ID del Punto de Interes: ";
                cin >> id;
                PuntoInteres* temp = new PuntoInteres(id, "", "", "");
                PuntoInteres* res = nullptr;
                if (avlPois->buscar(temp, res)) {
                    res->mostrar();
                }
                else {
                    cout << "\n  No encontrado.\n";
                }
                delete temp;
                FuncionesConsola::pausa();
            }
            else if (opcion == 4) {
                string cat;
                cout << "\n  Categoria (Turismo/Comercio/Salud/Educacion/Transporte): ";
                cin >> ws;
                getline(cin, cat);
                vector<PuntoInteres*> filtrados = avlPois->filtrar([cat](PuntoInteres* p) {
                    return p->getCategoria() == cat;
                    });
                cout << "\n  Coincidencias: " << filtrados.size() << "\n";
                for (int i = 0; i < (int)filtrados.size(); i++) {
                    filtrados[i]->mostrar();
                }
                FuncionesConsola::pausa();
            }
            else if (opcion == 5) {
                Ruta* rMin = nullptr;
                Ruta* rMax = nullptr;
                if (avlRutas->obtenerMinimo(rMin) && avlRutas->obtenerMaximo(rMax)) {
                    cout << "\n  Ruta mas corta:\n";
                    rMin->mostrar();
                    cout << "\n  Ruta mas larga:\n";
                    rMax->mostrar();
                }
                FuncionesConsola::pausa();
            }
        } while (opcion != 0);
    }

    void menuOrdenamientoAvanzadoYDataset() {
        int opcion = -1;
        do {
            FuncionesConsola::limpiar();
            cout << "       .-----------------------------------.\n";
            cout << "       |            [ O  -  o ]            |\n";
            cout << "       |-----------------------------------|\n";
            cout << "       | 10:45 AM              [|||  ] 85% |\n";
            cout << "       |-----------------------------------|\n";
            cout << "       |     SIMULACION Y ORDENAMIENTO     |\n";
            cout << "       |===================================|\n";
            cout << "       |                                   |\n";
            cout << "       |  1. Simular trafico y rutas (TXT) |\n";
            cout << "       |  2. Ordenar por distancia (Merge) |\n";
            cout << "       |  3. Ordenar por distancia (Quick) |\n";
            cout << "       |  4. Ordenar por codigo (Heap)     |\n";
            cout << "       |  5. Buscar ruta por distancia min |\n";
            cout << "       |  0. Volver                        |\n";
            cout << "       |                                   |\n";
            cout << "       '-----------------------------------'\n";

            cout << "\n       > Seleccione una opcion: ";
            cin >> opcion;

            if (opcion == 1) {
                int cant;
                cout << "\n  Cantidad de registros a generar (ej. 30, 50, 100): ";
                cin >> cant;
                if (cant > 0) {
                    limpiarDatasetMemoria();
                    datasetPois = GeneradorDataset::generarPuntosInteres(cant);
                    datasetRutas = GeneradorDataset::generarRutas(cant);
                    datasetReportes = GeneradorDataset::generarReportes(cant);

                    for (int i = 0; i < (int)datasetPois.size(); i++) avlPois->insertar(datasetPois[i]);
                    for (int i = 0; i < (int)datasetRutas.size(); i++) avlRutas->insertar(datasetRutas[i]);

                    GeneradorDataset::exportarDatasetTXT(datasetRutas, datasetPois, datasetReportes);
                    gRutas.cargarDesdeArchivo("Rutas.txt");
                    gPuntosInteres.cargarDesdeArchivo("PuntosInteres.txt");
                    gHistorial.registrarEvento(RegistroHistorial(contadorLogs++, "Simulacion", "Generados " + to_string(cant) + " registros", "11:05"));

                    cout << "\n  [OK] " << cant << " registros generados, cargados en AVLs y guardados en .txt.\n";
                }
                FuncionesConsola::pausa();
            }
            else if (opcion == 2) {
                auto compDist = [](Ruta* a, Ruta* b) { return a->getDistancia() <= b->getDistancia(); };
                OrdenamientoAvanzado<Ruta*>::ordenarPorMezcla(datasetRutas, 0, (int)datasetRutas.size() - 1, compDist);
                cout << "\n  --- RUTAS ORDENADAS (MERGE SORT) ---\n";
                for (int i = 0; i < (int)datasetRutas.size() && i < 15; i++) datasetRutas[i]->mostrar();
                FuncionesConsola::pausa();
            }
            else if (opcion == 3) {
                auto compDist = [](Ruta* a, Ruta* b) { return a->getDistancia() <= b->getDistancia(); };
                OrdenamientoAvanzado<Ruta*>::ordenarRapido(datasetRutas, 0, (int)datasetRutas.size() - 1, compDist);
                cout << "\n  --- RUTAS ORDENADAS (QUICK SORT) ---\n";
                for (int i = 0; i < (int)datasetRutas.size() && i < 15; i++) datasetRutas[i]->mostrar();
                FuncionesConsola::pausa();
            }
            else if (opcion == 4) {
                auto menorId = [](Ruta* a, Ruta* b) { return a->getIdRuta() < b->getIdRuta(); };
                OrdenamientoAvanzado<Ruta*>::ordenarHeap(datasetRutas, menorId);
                cout << "\n  --- RUTAS ORDENADAS (HEAP SORT POR CODIGO) ---\n";
                for (int i = 0; i < (int)datasetRutas.size() && i < 15; i++) datasetRutas[i]->mostrar();
                FuncionesConsola::pausa();
            }
            else if (opcion == 5) {
                auto compDist = [](Ruta* a, Ruta* b) { return a->getDistancia() <= b->getDistancia(); };
                OrdenamientoAvanzado<Ruta*>::ordenarPorMezcla(datasetRutas, 0, (int)datasetRutas.size() - 1, compDist);
                double minKm;
                cout << "\n  Ingrese distancia minima (km): ";
                cin >> minKm;
                int idx = BusquedaBinaria<Ruta*>::busquedaBinariaMejor(datasetRutas, [minKm](Ruta* r) {
                    return r->getDistancia() >= minKm;
                    });
                if (idx == -1) cout << "\n  Ninguna ruta supera los " << minKm << " km.\n";
                else {
                    cout << "\n  Primera ruta >= " << minKm << " km (Indice " << idx << "):\n";
                    datasetRutas[idx]->mostrar();
                }
                FuncionesConsola::pausa();
            }
        } while (opcion != 0);
    }
};

#endif