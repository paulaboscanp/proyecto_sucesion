#include "arbol.h"
#include <iostream>
#include <fstream>
#include <sstream>

ArbolBinario::ArbolBinario() {
    raiz = nullptr;
}

Nodo* ArbolBinario::obtenerRaiz() {
    return raiz;
}

void ArbolBinario::cargarCSV() {
    ifstream archivo("bin/datos.csv");

    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo." << endl;
        return;
    }

    string linea;
    string dato;

    getline(archivo, linea);

    while (getline(archivo, linea)) {
        stringstream ss(linea);

        Nodo* nuevo = new Nodo();

        getline(ss, dato, ',');
        nuevo->id = stoi(dato);

        getline(ss, nuevo->name, ',');

        getline(ss, nuevo->last_name, ',');

        getline(ss, dato, ',');
        nuevo->gender = dato[0];

        getline(ss, dato, ',');
        nuevo->age = stoi(dato);

        getline(ss, dato, ',');
        nuevo->id_boss = stoi(dato);

        getline(ss, dato, ',');
        nuevo->is_dead = stoi(dato);

        getline(ss, dato, ',');
        nuevo->in_jail = stoi(dato);

        getline(ss, dato, ',');
        nuevo->was_boss = stoi(dato);

        getline(ss, dato, ',');
        nuevo->is_boss = stoi(dato);

        cout << nuevo->id << " "
             << nuevo->name << " "
             << nuevo->last_name << endl;

        delete nuevo;
    }

    archivo.close();
}

Nodo* ArbolBinario::buscarNodo(Nodo* actual, int id) {
    if (actual == nullptr) {
        return nullptr;
    }

    if (actual->id == id) {
        return actual;
    }

    Nodo* encontrado = buscarNodo(actual->izquierdo, id);

    if (encontrado != nullptr) {
        return encontrado;
    }

    return buscarNodo(actual->derecho, id);
}

bool insertarHijo(Nodo* padre, Nodo* nuevo) {
    if (padre == nullptr || nuevo == nullptr) {
        return false;
    }

    if (padre->izquierdo == nullptr) {
        padre->izquierdo = nuevo;
        nuevo->padre = padre;
        return true;
    }

    if (padre->derecho == nullptr) {
        padre->derecho = nuevo;
        nuevo->padre = padre;
        return true;
    }

    return false;
}

void ArbolBinario::mostrarArbol(Nodo* actual) {
    if (actual == nullptr) {
        return;
    }

    cout << actual->id << " - "
         << actual->name << " "
         << actual->last_name << endl;

    mostrarArbol(actual->izquierdo);
    mostrarArbol(actual->derecho);
}