#ifndef ARBOL_H
#define ARBOL_H

#include "nodo.h"

class ArbolBinario {
private:
    Nodo* raiz;

public:
    ArbolBinario();

    Nodo* buscarNodo(Nodo* actual, int id);
    void insertarNodo(Nodo* nuevo);
    void cargarCSV();
    void mostrarArbol(Nodo* actual);
    void mostrarVivos(Nodo* actual);
    void modificarNodo();
    Nodo* obtenerRaiz();
};

bool validarDatos(Nodo* actual);

void pruebaModificacion();

void pruebaArbol();

#endif