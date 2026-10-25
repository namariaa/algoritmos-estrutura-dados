#include <iostream>
#include "avl.cpp"
#include "../imprimirNivel.cpp"

using namespace std;

int main () {
    int v;
    Avl list;
    for(int i = 0; i < 7; i++) {
        cin >> v;
        list.inserir(v);
    }

    imprimirNivel(list.head);
    list.remover(15);
    imprimirNivel(list.head);
    list.remover(10);
    imprimirNivel(list.head);
    list.remover(20);
    imprimirNivel(list.head);
    list.remover(8);
    imprimirNivel(list.head);
    list.remover(12);
    imprimirNivel(list.head);
    list.remover(17);
    imprimirNivel(list.head);
    list.remover(25);
    imprimirNivel(list.head);
    return 0;
}