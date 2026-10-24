#ifndef BinariaBusca
#include "EBinariaBuscaError.cpp"
#include <iostream>
#include <queue>

using namespace std;

class BinariaBusca {
    private:
    struct Node {
        Node *pai; 
        Node *filhoEsquerdo;
        Node *filhoDireita;
        int valor;
    };
    Node *head;
    int size;

    public:
    BinariaBusca() {
        this->size = 0;
        this->head = nullptr;
    }

    int binariaBuscaSize() {
        return this->size;
    }

    void imprimirNivel() {
        queue<Node*> fila;
        fila.push(this->head);

        while (!fila.empty()) {
            int quantidade = fila.size();

            for (int i = 0; i < quantidade; i++) {
                Node* atual = fila.front();
                fila.pop();
                cout << atual->valor << "  ";
                if (atual->filhoEsquerdo != nullptr) {
                    fila.push(atual->filhoEsquerdo);
                }
                if (atual->filhoDireita != nullptr) {
                    fila.push(atual->filhoDireita);
                }
            }
            cout << endl;
        }
    }

    Node *Busca(int valor) {
        if (this->head != nullptr) {
            Node *node = this->head;
            while (node != nullptr) {
                if (node->valor == valor) break;
                else if (valor > node->valor) {
                    if (node->filhoDireita != nullptr) node = node->filhoDireita;
                    else return node;
                } else {
                    if (node->filhoEsquerdo != nullptr) node = node->filhoEsquerdo;
                    else return node;
                }  
                if (node->filhoDireita == nullptr && node->filhoEsquerdo == nullptr) break;
            }
            return node;
        }
        return nullptr;
    }
     
    void inserir(int valor) {
        Node *pai = Busca(valor);
        if (pai != nullptr && pai->valor == valor) {
            throw EBinariaBuscaError("Esse elemento já existe na árvore");
        } else {
            Node *newNode = new Node();
            newNode->valor = valor;
            newNode->filhoDireita = nullptr;
            newNode->filhoEsquerdo = nullptr;
            if (this->head == nullptr) {
                this->head = newNode;
                newNode->pai = nullptr;
            } else {
                if (pai->valor < valor) {
                    pai->filhoDireita = newNode;
                } else {
                    pai->filhoEsquerdo = newNode;
                }
                newNode->pai = pai;
            }
            this->size++;
        }
    }

    void remover(int valor) {
        if (this->size == 0) {
            throw EBinariaBuscaError("A árvore está vazia.");
        } else {
            Node *node = Busca(valor);
            if (node->valor != valor) {
                throw EBinariaBuscaError("Esse elemento não existe na árvore.");
            } else {
                Node *pai = node->pai;
                Node *filhoDireita = node->filhoDireita;
                Node * filhoesquerdo = node->filhoEsquerdo;
                
                // Caso 1: Valor na folha
                if (filhoDireita == nullptr && filhoesquerdo == nullptr) {
                    if (pai->filhoEsquerdo != nullptr) {
                        if (pai->filhoEsquerdo->valor == node->valor) pai->filhoEsquerdo = nullptr;
                    }
                    if (pai->filhoDireita != nullptr) {
                        if (pai->filhoDireita->valor == node->valor) pai->filhoDireita = nullptr;
                    }
                }
                
                // Caso 2: Filho esquerdo ou direito estão vazios
                if (filhoDireita == nullptr && filhoesquerdo != nullptr) {
                    if (pai->filhoEsquerdo != nullptr) {
                        if (pai->filhoEsquerdo->valor == node->valor) { 
                            pai->filhoEsquerdo = filhoesquerdo;
                            filhoesquerdo->pai = pai;
                        }
                    }
                    if (pai->filhoDireita != nullptr) {
                        if (pai->filhoDireita->valor == node->valor) {
                            pai->filhoDireita = filhoesquerdo;
                            filhoesquerdo->pai = pai;
                        }
                    }
                } else if (filhoDireita != nullptr && filhoesquerdo == nullptr) {
                    if (pai->filhoEsquerdo != nullptr) {
                        if (pai->filhoEsquerdo->valor == node->valor) { 
                            pai->filhoEsquerdo = filhoDireita;
                            filhoDireita->pai = pai;
                        }
                    }
                    if (pai->filhoDireita != nullptr) {
                       if (pai->filhoDireita->valor == node->valor) {
                           pai->filhoDireita = filhoDireita;
                            filhoDireita->pai = pai;
                        }
                    }
                }
                
                // Caso 3: Tem dois filhos
                if (filhoDireita != nullptr && filhoesquerdo != nullptr) {
                    Node *maiorEsquerda = node->filhoEsquerdo;
                    while (maiorEsquerda != nullptr) {
                        if (maiorEsquerda->filhoDireita != nullptr) maiorEsquerda = maiorEsquerda->filhoDireita;
                        else break;
                    }
                    Node *paiMaioresquerda = maiorEsquerda->pai;
                    Node *direitoMaioresquerda = maiorEsquerda->filhoDireita;
                    Node *esquerdoMaioresquerda = maiorEsquerda->filhoEsquerdo;
                    
                    if (this->head == node) {
                        this->head = maiorEsquerda;
                        maiorEsquerda->pai = nullptr;
                    } else {
                        maiorEsquerda->pai = pai;
                        if (pai->filhoEsquerdo != nullptr) {
                            if (pai->filhoEsquerdo->valor == node->valor) { 
                                pai->filhoEsquerdo = maiorEsquerda;
                            }
                        }
                        if (pai->filhoDireita != nullptr) {
                            if (pai->filhoDireita->valor == node->valor) {
                                pai->filhoDireita = maiorEsquerda;
                            }
                        }
                    }
                    
                    maiorEsquerda->filhoEsquerdo = filhoesquerdo;
                    maiorEsquerda->filhoDireita = filhoDireita;
                    if (filhoDireita->valor == maiorEsquerda->valor) maiorEsquerda->filhoDireita = nullptr;
                    if (filhoesquerdo->valor == maiorEsquerda->valor) maiorEsquerda->filhoEsquerdo = nullptr;

                    if (esquerdoMaioresquerda != nullptr) {
                        node = esquerdoMaioresquerda;
                        if (paiMaioresquerda->filhoEsquerdo != nullptr) {
                            if (paiMaioresquerda->filhoEsquerdo->valor == maiorEsquerda->valor) { 
                                paiMaioresquerda->filhoEsquerdo = node;
                            }
                        }
                        if (paiMaioresquerda->filhoDireita != nullptr) {
                            if (paiMaioresquerda->filhoDireita->valor == maiorEsquerda->valor) {
                                paiMaioresquerda->filhoDireita = node;
                            }
                        }
                    }
                    if (esquerdoMaioresquerda == nullptr && direitoMaioresquerda == nullptr) {
                        if (paiMaioresquerda->filhoEsquerdo != nullptr) {
                            if (paiMaioresquerda->filhoEsquerdo->valor == maiorEsquerda->valor) { 
                                paiMaioresquerda->filhoEsquerdo = nullptr;
                            }
                        }
                        if (paiMaioresquerda->filhoDireita != nullptr) {
                            if (paiMaioresquerda->filhoDireita->valor == maiorEsquerda->valor) {
                                paiMaioresquerda->filhoDireita = nullptr;
                            }
                        }
                    }
                }
                delete node;
                this->size--;
            }
        }
    }
};

#endif