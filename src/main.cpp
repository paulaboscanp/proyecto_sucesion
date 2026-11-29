#include <iostream>
#include "arbol.h"

using namespace std;

int main() {
    ArbolBinario arbol;
    int opcion;

    do {
        cout << endl;
        cout << "----- MENU PRINCIPAL -----" << endl;
        cout << "1. Mostrar datos del CSV" << endl;
        cout << "2. Prueba del arbol" << endl;
        cout << "3. Prueba de modificacion" << endl;
        cout << "4. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                arbol.cargarCSV();
                break;

            case 2:
                pruebaArbol();
                break;

            case 3:
                pruebaModificacion();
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