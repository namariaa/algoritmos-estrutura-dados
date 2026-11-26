using namespace std;

#pragma once

struct Verticie;

struct Aresta {
    public:
    int value;
    bool direcionada;
    Verticie *vertex1;
    Verticie *vertex2;

    Aresta (int valor, Verticie *v1, Verticie *v2, bool direcionada) {
        this->value = valor;
        this->vertex1 = v1;
        this->vertex2 = v2;
        this->direcionada = direcionada;
    }
};
