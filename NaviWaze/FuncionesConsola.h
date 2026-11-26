#ifndef FUNCIONES_CONSOLA_H
#define FUNCIONES_CONSOLA_H

#include <iostream>
#include <cstdlib>

using namespace std;

class FuncionesConsola {
public:
    static void limpiar() {
        system("cls");
    }

    static void pausa() {
        cout << "\nPresione ENTER para continuar...";
        cin.ignore();
        cin.get();
    }
};

#endif