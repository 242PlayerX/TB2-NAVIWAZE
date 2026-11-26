#ifndef PUNTO_INTERES_H
#define PUNTO_INTERES_H

#include <iostream>
#include <string>

using namespace std;

class PuntoInteres {
private:
    int id;
    string nombre;
    string distrito;
    string categoria;

public:
    PuntoInteres(
        int _id = 0,
        string _nombre = "",
        string _distrito = "",
        string _categoria = ""
    )
        : id(_id),
        nombre(_nombre),
        distrito(_distrito),
        categoria(_categoria) {
    }

    int getId() const {
        return id;
    }

    string getNombre() const {
        return nombre;
    }

    string getDistrito() const {
        return distrito;
    }

    string getCategoria() const {
        return categoria;
    }

    void mostrar() const {
        cout << "\n  ID: " << id;
        cout << "\n  Nombre: " << nombre;
        cout << "\n  Distrito: " << distrito;
        cout << "\n  Categoria: " << categoria << "\n";
    }
};

#endif