#include <iostream>
#include "binariaBusca.cpp"

using namespace std;

int main () {
    int v, capacidade;
    BinariaBusca list;
    for(int i = 0; i < 6; i++) {
        cin >> v;
        list.inserir(v);
    }

    list.imprimirNivel();
    list.remover(65);
    list.imprimirNivel();
    return 0;
}