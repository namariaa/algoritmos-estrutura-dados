#include "grafo.cpp"

int main() {
    Grafo g;

    g.insertVertex("A");
    g.insertVertex("B");
    g.insertVertex("C");
    g.insertVertex("D");

    Verticie* a = g.getVerticie("A");
    Verticie* b = g.getVerticie("B");
    Verticie* c = g.getVerticie("C");
    Verticie* d = g.getVerticie("D");

    g.insertEdge(10, a, b, false);
    g.insertEdge(20, b, c, true);
    g.insertEdge(30, c, d, false);
    g.insertEdge(40, a, c, true);

    g.showAll();

    return 0;
}