#pragma once
#include <iostream>
#include <vector>
#include <queue>
#include <string>

using namespace std;

class CArco {
public:
    int destino;
    int peso;

    CArco(int destino, int peso) {
        this->destino = destino;
        this->peso = peso;
    }
};

template <typename T>
class CVertice {
public:
    T dato;
    vector<CArco*> arcos;

    CVertice(T dato) {
        this->dato = dato;
    }
};

template <typename T>
class CGrafo {
private:
    vector<CVertice<T>*> vertices;
    bool dirigido;

    void dfsDesde(int v, vector<bool>& visitado) {
        visitado[v] = true;
        cout << "  " << obtenerVertice(v) << endl;
        for (int j = 0; j < cantidadArcos(v); j++) {
            int u = obtenerDestino(v, j);
            if (!visitado[u]) dfsDesde(u, visitado);
        }
    }

    void mostrarRuta(vector<int>& anterior, int destino) {
        vector<int> ruta;
        for (int v = destino; v != -1; v = anterior[v]) {
            ruta.push_back(v);
        }
        cout << "  ";
        for (int i = (int)ruta.size() - 1; i >= 0; i--) {
            cout << obtenerVertice(ruta[i]);
            if (i > 0) cout << " -> ";
        }
        cout << endl;
        cout << "  Tramos: " << ruta.size() - 1 << endl;
    }

public:
    CGrafo(bool dirigido) {
        this->dirigido = dirigido;
    }

    ~CGrafo() {
        for (int i = 0; i < (int)vertices.size(); i++) {
            for (int j = 0; j < (int)vertices[i]->arcos.size(); j++) {
                delete vertices[i]->arcos[j];
            }
            delete vertices[i];
        }
    }

    int adicionarVertice(T dato) {
        vertices.push_back(new CVertice<T>(dato));
        return (int)vertices.size() - 1;
    }

    void adicionarArco(int origen, int destino, int peso = 1) {
        vertices[origen]->arcos.push_back(new CArco(destino, peso));
        if (!dirigido) {
            vertices[destino]->arcos.push_back(new CArco(origen, peso));
        }
    }

    int cantidadVertice() {
        return (int)vertices.size();
    }

    T obtenerVertice(int pos) {
        return vertices[pos]->dato;
    }

    int cantidadArcos(int pos) {
        return (int)vertices[pos]->arcos.size();
    }

    int obtenerDestino(int pos, int posArco) {
        return vertices[pos]->arcos[posArco]->destino;
    }

    int obtenerPeso(int pos, int posArco) {
        return vertices[pos]->arcos[posArco]->peso;
    }

    void mostrar(bool conPeso) {
        for (int i = 0; i < cantidadVertice(); i++) {
            cout << "  " << obtenerVertice(i) << ": ";
            for (int j = 0; j < cantidadArcos(i); j++) {
                cout << obtenerVertice(obtenerDestino(i, j)) << " ";
                if (conPeso) cout << "(" << obtenerPeso(i, j) << ") ";
            }
            cout << endl;
        }
    }

    void bfs(int inicio) {
        vector<int> nivel(cantidadVertice(), -1);
        queue<int> cola;
        nivel[inicio] = 0;
        cola.push(inicio);

        while (!cola.empty()) {
            int v = cola.front();
            cola.pop();
            cout << "  " << obtenerVertice(v) << " (nivel " << nivel[v] << ")" << endl;

            for (int j = 0; j < cantidadArcos(v); j++) {
                int u = obtenerDestino(v, j);
                if (nivel[u] == -1) {
                    nivel[u] = nivel[v] + 1;
                    cola.push(u);
                }
            }
        }
    }

    void dfs(int inicio) {
        vector<bool> visitado(cantidadVertice(), false);
        dfsDesde(inicio, visitado);
    }

    void dijkstra(int origen, int destino) {
        int n = cantidadVertice();
        int infinito = 1000000000;
        vector<int> distancia(n, infinito);
        vector<int> anterior(n, -1);
        vector<bool> listo(n, false);
        distancia[origen] = 0;
        int paso = 1;

        while (true) {
            int u = -1;
            for (int i = 0; i < n; i++) {
                if (!listo[i] && distancia[i] != infinito && (u == -1 || distancia[i] < distancia[u]))
                    u = i;
            }
            if (u == -1) break;

            listo[u] = true;
            cout << "  Paso " << paso++ << ": sale " << obtenerVertice(u) << " (distancia " << distancia[u] << ")" << endl;
            if (u == destino) break;

            for (int j = 0; j < cantidadArcos(u); j++) {
                int v = obtenerDestino(u, j);
                int nueva = distancia[u] + obtenerPeso(u, j);
                if (nueva < distancia[v]) {
                    distancia[v] = nueva;
                    anterior[v] = u;
                }
            }
        }

        if (distancia[destino] == infinito) {
            cout << "  No existe ruta entre los puntos." << endl;
        }
        else {
            mostrarRuta(anterior, destino);
            cout << "  Distancia total: " << distancia[destino] << endl;
        }
    }

    int obtenerDistanciaMinima(int origen, int destino) {
        int n = cantidadVertice();
        int infinito = 1000000000;
        vector<int> distancia(n, infinito);
        vector<bool> listo(n, false);
        distancia[origen] = 0;

        while (true) {
            int u = -1;
            for (int i = 0; i < n; i++) {
                if (!listo[i] && distancia[i] != infinito && (u == -1 || distancia[i] < distancia[u]))
                    u = i;
            }
            if (u == -1 || u == destino) break;
            listo[u] = true;

            for (int j = 0; j < cantidadArcos(u); j++) {
                int v = obtenerDestino(u, j);
                int nueva = distancia[u] + obtenerPeso(u, j);
                if (nueva < distancia[v]) distancia[v] = nueva;
            }
        }
        return distancia[destino] == infinito ? -1 : distancia[destino];
    }

    bool existeCamino(int origen, int destino) {
        return obtenerDistanciaMinima(origen, destino) != -1;
    }

    int totalArcos() {
        int total = 0;
        for (int i = 0; i < cantidadVertice(); i++) {
            total += cantidadArcos(i);
        }
        return dirigido ? total : total / 2;
    }
};