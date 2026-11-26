#include "iostream"
#include <vector>
#include "aresta.cpp"
#include "verticie.cpp"
#include "EGrafoError.cpp"

using namespace std;

class Grafo {
    private:
    vector<Verticie*> verticies;
    vector<Aresta*> arestas;

    public:
    
    void insertVertex(string v){
        Verticie *newV = new Verticie(v);
        this->verticies.push_back(newV);

    }

    void insertEdge(int valor, Verticie *v1, Verticie *v2, bool direcionada) {
        Aresta *newA = new Aresta(valor, v1, v2, direcionada);

        // Adiciona a aresta ao grafo
        this->arestas.push_back(newA);

        // Adiciona a aresta aos vértices
        v1->incidents.push_back(newA);

        if (v1 != v2) {
            v2->incidents.push_back(newA);
        }
    }

    void removeVertex(Verticie *v){
        // Remove as arestas dos nós do outro lado
        for (int i = 0; v->incidents.size(); i++) {
            Verticie *v2 = v->incidents[i]->vertex1;
            if (v2->value == v->value) {
                v2 = v->incidents[i]->vertex2;
            }
            for (int j = 0; j < v2->incidents.size(); j++) {
                if (v2->incidents[j]->vertex1->value == v->value || v2->incidents[j]->vertex2->value == v->value) {
                    v2->incidents.erase(v2->incidents.begin() + j);
                }
            }
        }

        // Remove verticie da lista de veriticies
        for (int i = 0; this->verticies.size(); i++) {
            if (this->verticies[i]->value == v->value) {
                this->verticies.erase(this->verticies.begin() + i);
            }
        }

        //Remove arestas da lista de arestas
        for (int i = 0; this->arestas.size(); i++) {
            if (this->arestas[i]->vertex1->value == v->value || this->arestas[i]->vertex2->value == v->value) {
                Aresta *a = this->arestas[i];
                this->arestas.erase(this->arestas.begin() + i);
                delete a;
            }
        }
    }

    void removeEdge(Aresta *a){
        // Remove a arestas dos vérticies
        for (int i = 0; a->vertex1->incidents.size(); i++) {
            if (a->vertex1->incidents[i]->value == a->value) {
                a->vertex1->incidents.erase(a->vertex1->incidents.begin() + i);
            }
        }

        for (int i = 0; a->vertex2->incidents.size(); i++) {
            if (a->vertex2->incidents[i]->value == a->value) {
                a->vertex2->incidents.erase(a->vertex2->incidents.begin() + i);
            }
        }

        //Remove aresta da lista de arestas
        for (int i = 0; this->arestas.size(); i++) {
            if (this->arestas[i]->value == a->value) {
                Aresta *a = this->arestas[i];
                this->arestas.erase(this->arestas.begin() + i);
                delete a;
            }
        }
    }

    Verticie *getVerticie(string valor){
        for (int i = 0; i < this->verticies.size(); i++) {
            if (this->verticies[i]->value == valor) return this->verticies[i]; 
        }
        throw new EGrafoError("O vérticie com esse vlaor não existe");
    }

    void showAll() const {
        cout << "Total de vértices: " << this->verticies.size() << endl;

        cout << "Total de arestas: " << this->arestas.size() << endl;

        for (Verticie* v : this->verticies) {
            cout << "\nVértice: " << v->value << endl;

            if (v->incidents.empty()) {
                cout << "  Nenhuma aresta incidente\n";
                continue;
            }

            for (Aresta* a : v->incidents) {

                cout << "  Aresta (" << a->value << "): ";

                if (!a->direcionada) {
                    Verticie* vizinho =
                        a->vertex1 == v
                        ? a->vertex2
                        : a->vertex1;

                    cout << v->value
                         << " -- "
                         << vizinho->value;

                } else if (a->vertex1 == v) {

                    cout << v->value
                         << " --> "
                         << a->vertex2->value;

                } else {

                    cout << v->value
                         << " <-- "
                         << a->vertex1->value;
                }

                cout << endl;
            }
        }

        cout << "\n===========================\n";
    }

    vector<Aresta*> incidentEdges(Verticie *v){
        return v->incidents;
    }

    vector<Aresta*> Edges(){
        return this->arestas;
    }

    vector<Verticie*> Vertex(){
        return this->verticies;
    }

    bool isDirected(Aresta *e){
        return e->direcionada;
    }
};