#ifndef USUARIO_H
#define USUARIO_H

#include <iostream>
#include <string>

using namespace std;

class Usuario {
private:
    int id;
    string nombre;
    int puntos;

public:
    Usuario(int _id = 0, string _nom = "", int _pts = 0)
        : id(_id), nombre(_nom), puntos(_pts) {
    }

    int getId() const { return id; }
    string getNombre() const { return nombre; }
    int getPuntos() const { return puntos; }

    void mostrar() const {
        cout << "  Usuario ID: " << id << " | Nombre: " << nombre << " | Puntos: " << puntos << endl;
    }
};

#endif