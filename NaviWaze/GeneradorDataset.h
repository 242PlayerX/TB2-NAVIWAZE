#pragma once
#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include "Ruta.h"
#include "PuntoInteres.h"
#include "ReporteTrafico.h"
#include "CGrafo.h"

using namespace std;

class GeneradorDataset {
public:
    static void inicializarSemilla() {
        srand((unsigned int)time(nullptr));
    }

    static vector<PuntoInteres*> generarPuntosInteres(int cantidad) {
        vector<PuntoInteres*> lista;
        string nombres[] = {
            "Larcomar", "Parque Kennedy", "Jockey Plaza", "Real Plaza Salaverry",
            "Hospital Rebagliati", "UPC Monterrico", "Parque de la Reserva",
            "Estacion Central", "Plaza San Miguel", "Peaje Ramiro Priale"
        };
        string distritos[] = {
            "Miraflores", "Miraflores", "Santiago de Surco", "Jesus Maria",
            "Jesus Maria", "Santiago de Surco", "Cercado de Lima",
            "Cercado de Lima", "San Miguel", "Ate Vitarte"
        };
        string categorias[] = {
            "Turismo", "Turismo", "Comercio", "Comercio",
            "Salud", "Educacion", "Turismo",
            "Transporte", "Comercio", "Transporte"
        };

        for (int i = 1; i <= cantidad; i++) {
            int idx = (i - 1) % 10;
            string nombre = (i <= 10) ? nombres[idx] : (nombres[idx] + " #" + to_string(i));
            lista.push_back(new PuntoInteres(i, nombre, distritos[idx], categorias[idx]));
        }
        return lista;
    }

    static vector<Ruta*> generarRutas(int cantidad) {
        vector<Ruta*> lista;
        string distritos[] = {
            "Lima", "San Isidro", "Miraflores", "Santiago de Surco", "La Molina",
            "San Borja", "Barranco", "Chorrillos", "Jesus Maria", "La Victoria"
        };

        for (int i = 1; i <= cantidad; i++) {
            string origen = distritos[rand() % 10];
            string destino = distritos[rand() % 10];
            while (origen == destino) destino = distritos[rand() % 10];
            double distancia = 1.5 + (rand() % 180) / 10.0;
            lista.push_back(new Ruta(i, origen, destino, distancia));
        }
        return lista;
    }

    static vector<ReporteTrafico*> generarReportes(int cantidad) {
        vector<ReporteTrafico*> lista;
        string tipos[] = { "Accidente", "Congestion", "Obras", "Via Cerrada", "Semaforo Malogrado" };
        string zonas[] = { "Javier Prado", "Av. Arequipa", "Via Expresa", "Panamericana Sur", "La Molina", "Costa Verde" };
        string usuarios[] = { "1651", "1202", "1054", "1798", "1309" };
        string comentarios[] = { "Trafico lento", "Choque leve", "Desvio habilitado", "Precaucion en la via", "Congestion moderada" };

        for (int i = 1; i <= cantidad; i++) {
            string tipo = tipos[rand() % 5];
            string zona = zonas[rand() % 6];
            string grav = to_string(1 + rand() % 5);
            string user = usuarios[rand() % 5];
            ReporteTrafico* rep = new ReporteTrafico(i, tipo, zona, grav, user);
            rep->agregarComentario(comentarios[rand() % 5]);
            lista.push_back(rep);
        }
        return lista;
    }

    static CGrafo<string>* generarRedVialLima() {
        CGrafo<string>* mapa = new CGrafo<string>(false);
        string distritos[] = {
            "Lima", "San Isidro", "Miraflores", "Santiago de Surco", "La Molina",
            "San Borja", "Barranco", "Jesus Maria", "Lince", "La Victoria"
        };

        for (int i = 0; i < 10; i++) {
            mapa->adicionarVertice(distritos[i]);
        }

        mapa->adicionarArco(0, 1, 5);
        mapa->adicionarArco(0, 2, 9);
        mapa->adicionarArco(0, 9, 3);
        mapa->adicionarArco(1, 2, 4);
        mapa->adicionarArco(1, 5, 3);
        mapa->adicionarArco(1, 7, 4);
        mapa->adicionarArco(1, 8, 3);
        mapa->adicionarArco(2, 6, 3);
        mapa->adicionarArco(3, 4, 6);
        mapa->adicionarArco(3, 5, 5);
        mapa->adicionarArco(5, 9, 4);
        mapa->adicionarArco(7, 8, 2);

        return mapa;
    }

    static void exportarDatasetTXT(vector<Ruta*>& rutas, vector<PuntoInteres*>& pois, vector<ReporteTrafico*>& reportes) {
        ofstream fRutas("Rutas.txt");
        if (fRutas.is_open()) {
            for (int i = 0; i < (int)rutas.size(); i++) {
                fRutas << rutas[i]->getIdRuta() << " "
                    << quoted(rutas[i]->getOrigen()) << " "
                    << quoted(rutas[i]->getDestino()) << " "
                    << rutas[i]->getDistancia() << "\n";
            }
            fRutas.close();
        }

        ofstream fPois("PuntosInteres.txt");
        if (fPois.is_open()) {
            for (int i = 0; i < (int)pois.size(); i++) {
                fPois << pois[i]->getId() << " "
                    << quoted(pois[i]->getNombre()) << " "
                    << quoted(pois[i]->getDistrito()) << " "
                    << quoted(pois[i]->getCategoria()) << "\n";
            }
            fPois.close();
        }

        ofstream fRep("Reportes.txt");
        if (fRep.is_open()) {
            for (int i = 0; i < (int)reportes.size(); i++) {
                string com = reportes[i]->cantComentarios > 0 ? reportes[i]->comentarios[0] : "Sin comentarios";
                fRep << reportes[i]->idReporte << " "
                    << quoted(reportes[i]->tipoReporte) << " "
                    << quoted(reportes[i]->zona) << " "
                    << quoted(reportes[i]->gravedad) << " "
                    << quoted(reportes[i]->idUsuario) << " "
                    << quoted(com) << "\n";
            }
            fRep.close();
        }
    }
};