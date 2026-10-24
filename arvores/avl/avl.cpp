#include <queue>
#include <iostream>
#include "./EAvlError.cpp"
#include "../rotacoes.cpp"

using namespace std;

class Avl {
private:
    struct Node {
        int valor;
        Node *filhoDireita;
        Node *filhoEsquerdo;
        Node *pai;
        int fb = 0;
    };
    Node *head;
    int size;
    
public:
    Avl() {
        this->size = 0;
        this->head = nullptr;
    }

    void imprimirNivel() {
        if (this->head != nullptr) {
            queue<Node*> fila;
            fila.push(this->head);
    
            while (!fila.empty()) {
                int quantidade = fila.size();
    
                for (int i = 0; i < quantidade; i++) {
                    Node* atual = fila.front();
                    fila.pop();
                    cout << "VALOR :" << atual->valor << " FB: " << atual->fb << "   ";
                    if (atual->filhoEsquerdo != nullptr) {
                        fila.push(atual->filhoEsquerdo);
                    }
                    if (atual->filhoDireita != nullptr) {
                        fila.push(atual->filhoDireita);
                    }
                }
                cout << endl;
            }
        } else {
            throw EAvlError("Não há elementos para exibir");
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

    void atualiarFB(Node *node,int nodeFb, string type) {
        while (node != nullptr) {
            cout << "ENTROU ATUALIZAR " << node->valor << " " << " " << node->fb << endl;
            node->fb += nodeFb;

            // Salvando fb dos filhos
            int fbEsquerdo = 0;
            int fbDireito = 0;
            if (node->filhoEsquerdo !=nullptr) {
                fbEsquerdo = node->filhoEsquerdo->fb;
            }
            if (node->filhoDireita !=nullptr) {
                fbDireito = node->filhoDireita->fb;
            }
            // Vendo se precisa balancear
            if (nodeFb > 1) {
                if (fbDireito < 0) RotacaoDuplaEsquerda(node);
                else RotacaoEsquerda(node);
                
                if (node->filhoDireita != nullptr) node->fb = node->filhoDireita->fb + 1 - fbEsquerdo;
                else node->fb = -fbEsquerdo;
                if (node->pai->filhoDireita != nullptr) node->pai->fb = node->pai->filhoDireita->fb - node->fb;
                else node->pai->fb = -node->fb;
            } else if (nodeFb < -1) {
                if (fbEsquerdo > 0) RotacaoDuplaDireita(node);
                else RotacaoDireita(node);
                
                if (node->filhoEsquerdo != nullptr) node->fb = fbDireito - node->filhoEsquerdo->fb + 1;
                else node->fb = fbEsquerdo;
                if (node->pai->filhoEsquerdo != nullptr) node->pai->fb = node->fb - node->pai->filhoEsquerdo->fb ;
                else node->pai->fb = node->fb;
            }
            
            // Partindo para a próxima
            cout << "ATUALIZAR " << fbDireito << " "  << fbEsquerdo << " " << nodeFb << endl;
            if (node->pai != nullptr) {
                if (node->pai->filhoEsquerdo == node) {
                    if (type == "inserir") nodeFb = -1;
                    else nodeFb = 1; 
                } else {
                    if (type == "inserir") nodeFb = 1;
                    else nodeFb = -1; 
                }
            }
            node = node->pai;
        }
    }
     
    void inserir(int v) {
        Node *paiNewNode = Busca(v);
        if (paiNewNode !=nullptr && paiNewNode->valor == v) throw new EAvlError("Elemento já existe na árvore");
        Node *newNode = new Node();
        newNode->valor = v;
        cout << "COMEÇOU " << endl;
        
        if (this->head == nullptr) {
            newNode->pai = nullptr;
            this->head = newNode;
        } else {
            newNode->pai = paiNewNode;
        }

        int fbPai = 0;
        if (paiNewNode != nullptr) {
            if (paiNewNode->valor > v) {
                paiNewNode->filhoEsquerdo = newNode;
                fbPai = -1;
            } else {
                paiNewNode->filhoDireita = newNode;
                fbPai = 1;
            }
        }
            

        newNode->fb = 0;
        cout << "AQUI " << newNode->valor << endl;

        if (newNode->pai != nullptr) {
            atualiarFB(newNode->pai, fbPai, "inserir");
        }

        cout << "AFTER " << newNode->valor << endl;

        this->size++;
    }

    void remover(int v) {
        Node *node = Busca(v);
        if (node->valor != v) throw new EAvlError("Elemento não existe na árvore");

        Node *pai = node->pai;
        Node *filhoDireita = node->filhoDireita;
        Node * filhoesquerdo = node->filhoEsquerdo;
        
        // Caso 1: Valor na folha
        if (filhoDireita == nullptr && filhoesquerdo == nullptr) {
            if (pai != nullptr) {
                if (pai->filhoEsquerdo != nullptr) {
                    if (pai->filhoEsquerdo->valor == node->valor) pai->filhoEsquerdo = nullptr;
                }
                if (pai->filhoDireita != nullptr) {
                    if (pai->filhoDireita->valor == node->valor) pai->filhoDireita = nullptr;
                }
            }
            if (this->head == node) this->head = nullptr;
        }
        
        // Caso 2: Filho esquerdo ou direito estão vazios
        if (filhoDireita == nullptr && filhoesquerdo != nullptr) {
            if (pai != nullptr) {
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
            } else {
                this->head = filhoesquerdo;
                filhoesquerdo->pai = nullptr;
            }
        } else if (filhoDireita != nullptr && filhoesquerdo == nullptr) {
            if (pai != nullptr) {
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
            } else {
                this->head = filhoDireita;
                filhoDireita->pai = nullptr;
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
            pai = paiMaioresquerda;
            if (pai == node) pai = maiorEsquerda;
        }
        int fbPai = 0;
        if (pai != nullptr) {
            if (pai->valor > v) {
                fbPai = 1;
            } else {
                fbPai = -1; //Sinal inverte da inseerção pois eu removi
            }
        }
        if (pai != nullptr) {
            atualiarFB(pai, fbPai, "inserir");
        }
        cout << "MAIOR ESQUERDA " << node->valor << endl;
        delete node;
        this->size--;
    }

};
