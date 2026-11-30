#include <iostream>
#include <limits>
#include "arbol.h"

using namespace std;

int main() {
    ArbolBinario arbol;
    arbol.cargarCSV();
    if (!arbol.validarArbol(arbol.obtenerRaiz(), nullptr)) {
        cout << "Error en la estructura del arbol" << endl;
        return 1;
    }
    int opcion;

    do {
        cout << endl;
        cout << "----- MENU PRINCIPAL -----" << endl;
        cout << "1. Mostrar datos del CSV" << endl;
        cout << "2. Mostrar registros vivos" << endl;
        cout << "3. Modificar datos" << endl;
        cout << "4. Salir" << endl;
        cout << "Seleccione una opcion: ";
            if (!(cin >> opcion)) {
                if (cin.eof()) {
                    return 0;
                }

                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Debe ingresar un numero" << endl;
                opcion = 0;
                continue;
            }

        switch (opcion) {
            case 1:
                arbol.mostrarArbol(arbol.obtenerRaiz());
                break;

            case 2:
                arbol.mostrarVivos(arbol.obtenerRaiz());
                break;

            case 3:
                arbol.modificarNodo();
                break;

            case 4:
                cout << "Fin del programa" << endl;
                break;

            default:
                cout << "Opcion invalida" << endl;
        }

    } while (opcion != 4);

    return 0;
}