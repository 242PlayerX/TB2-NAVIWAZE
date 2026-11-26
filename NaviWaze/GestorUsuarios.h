#ifndef GESTOR_USUARIOS_H
#define GESTOR_USUARIOS_H

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include "Usuario.h"

using namespace std;

class GestorUsuarios {
private:
    Usuario usuariosRegistrados[10];
    int cantidadUsuarios;

public:
    GestorUsuarios() : cantidadUsuarios(0) {

        srand(time(NULL));

        usuariosRegistrados[0] = Usuario(1651, "Carlos", 50);
        usuariosRegistrados[1] = Usuario(1202, "Maria", 120);
        usuariosRegistrados[2] = Usuario(1054, "Juan", 30);
        usuariosRegistrados[3] = Usuario(1798, "Martin", 56);
        usuariosRegistrados[4] = Usuario(1309, "Cesar", 70);

        cantidadUsuarios = 5;

    }

    Usuario obtenerUsuarioAleatorio() {
        int idx = rand() % cantidadUsuarios;
        return usuariosRegistrados[idx];
    }
};

#endif