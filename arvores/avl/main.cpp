#include <iostream>
#include "avl.cpp"

using namespace std;

int main () {
    int v;
    Avl list;
    for(int i = 0; i < 7; i++) {
        cin >> v;
        list.inserir(v);
    }

    list.imprimirNivel();
    list.remover(10);
    list.imprimirNivel();
    list.remover(30);
    list.imprimirNivel();
    list.remover(20);
    list.imprimirNivel();
    return 0;
}