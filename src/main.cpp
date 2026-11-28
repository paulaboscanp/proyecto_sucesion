#include <iostream>
#include "arbol.h"

using namespace std;

int main() {
    ArbolBinario arbol;

    arbol.cargarCSV();

    pruebaArbol();

    return 0;
}