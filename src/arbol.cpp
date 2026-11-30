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

        insertarNodo(nuevo);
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

void pruebaArbol() {
    Nodo a;
    Nodo b;
    Nodo c;

    a.id = 1;
    b.id = 2;
    c.id = 3;

    a.name = "A";
    b.name = "B";
    c.name = "C";

    insertarHijo(&a, &b);
    insertarHijo(&a, &c);

    ArbolBinario arbol;

    cout << endl;
    cout << "Recorrido de prueba:" << endl;
    arbol.mostrarArbol(&a);

    Nodo* encontrado = arbol.buscarNodo(&a, 2);

    if (encontrado != nullptr) {
        cout << "Nodo encontrado: "
             << encontrado->id << endl;
    }
    Nodo ejemplo;

    ejemplo.id = 10;
    ejemplo.name = "Carlos";
    ejemplo.last_name = "Perez";
    ejemplo.age = 30;
    ejemplo.gender = 'H';

    cout << endl;

    if (validarDatos(&ejemplo)) {
    cout << "Datos validos" << endl;
    } else {
        cout << "Datos invalidos" << endl;
    }

        cout << endl;
    cout << "Pruebas adicionales:" << endl;

    if (arbol.buscarNodo(&a, 99) == nullptr) {
        cout << "Nodo no encontrado" << endl;
    }

    Nodo d;
    d.id = 4;
    d.name = "D";

    if (!insertarHijo(&a, &d)) {
        cout << "El nodo ya tiene dos hijos" << endl;
    }

    ejemplo.age = -5;

    if (!validarDatos(&ejemplo)) {
        cout << "Edad invalida" << endl;
    }
}

bool validarDatos(Nodo* actual) {
    if (actual == nullptr) {
        return false;
    }

    if (actual->id <= 0) {
        return false;
    }

    if (actual->name.empty()) {
        return false;
    }

    if (actual->last_name.empty()) {
        return false;
    }

    if (actual->age < 0 || actual->age > 120) {
        return false;
    }

    if (actual->gender != 'H' && actual->gender != 'M') {
        return false;
    }

    return true;
}

void pruebaModificacion() {
    Nodo ejemplo;

    ejemplo.id = 20;
    ejemplo.name = "Pedro";
    ejemplo.last_name = "Lopez";
    ejemplo.age = 25;
    ejemplo.gender = 'H';

    Nodo* actual = &ejemplo;

    cout << endl;
    cout << "Datos originales:" << endl;
    cout << actual->name << " "
         << actual->last_name << " - "
         << actual->age << endl;

    actual->name = "Pablo";
    actual->age = 26;

    if (validarDatos(actual)) {
        cout << "Datos modificados:" << endl;
        cout << actual->name << " "
             << actual->last_name << " - "
             << actual->age << endl;
    }
}

void ArbolBinario::insertarNodo(Nodo* nuevo) {
    if (raiz == nullptr) {
        raiz = nuevo;
        return;
    }

    Nodo* actual = raiz;

    while (actual != nullptr) {
        if (nuevo->id < actual->id) {
            if (actual->izquierdo == nullptr) {
                actual->izquierdo = nuevo;
                nuevo->padre = actual;
                return;
            }

            actual = actual->izquierdo;
        } else if (nuevo->id > actual->id) {
            if (actual->derecho == nullptr) {
                actual->derecho = nuevo;
                nuevo->padre = actual;
                return;
            }

            actual = actual->derecho;
        } else {
            delete nuevo;
            return;
        }
    }
}

void ArbolBinario::mostrarVivos(Nodo* actual) {
    if (actual == nullptr) {
        return;
    }

    if (!actual->is_dead) {
        cout << actual->id << " - "
             << actual->name << " "
             << actual->last_name << endl;
    }

    mostrarVivos(actual->izquierdo);
    mostrarVivos(actual->derecho);
}

void ArbolBinario::modificarNodo() {
    int id;

    cout << "Ingrese el ID del nodo: ";

    if (!(cin >> id)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "ID invalido" << endl;
        return;
    }

    Nodo* actual = buscarNodo(raiz, id);

    if (actual == nullptr) {
        cout << "Nodo no encontrado" << endl;
        return;
    }

    Nodo copia = *actual;

    cin.ignore(10000, '\n');

    cout << "Nombre: ";
    getline(cin, copia.name);

    cout << "Apellido: ";
    getline(cin, copia.last_name);

    cout << "Genero (H/M): ";
    cin >> copia.gender;

    cout << "Edad: ";
    cin >> copia.age;

    int estado;

    cout << "Fallecido (0/1): ";
    cin >> estado;

    if (cin.fail() || (estado != 0 && estado != 1)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Estado invalido" << endl;
        return;
    }

    copia.is_dead = estado;

    if (cin.fail() || !validarDatos(&copia)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Datos invalidos" << endl;
        return;
    }

    *actual = copia;

    cout << "Datos modificados correctamente" << endl;
}

bool ArbolBinario::validarArbol(Nodo* actual, Nodo* padre) {
    if (actual == nullptr) {
        return true;
    }

    if (actual->padre != padre) {
        return false;
    }

    return validarArbol(actual->izquierdo, actual) &&
           validarArbol(actual->derecho, actual);
}