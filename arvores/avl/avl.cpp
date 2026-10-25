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
    int size;
    
public:
    Node *head;
    Avl() {
        this->size = 0;
        this->head = nullptr;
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

    void rotacionar(Node *node) {
        int nodeFb = node->fb;
        int fbEsquerdo = 0;
        int fbDireito = 0;
        if (node->filhoEsquerdo !=nullptr) {
            fbEsquerdo = node->filhoEsquerdo->fb;
        }
        if (node->filhoDireita !=nullptr) {
            fbDireito = node->filhoDireita->fb;
        }

        // Vendo se precisa rotacionar
        cout << "ROTACIONAR " << node->valor << " " <<  nodeFb << " " << fbDireito << " " << fbEsquerdo << endl;
        if (nodeFb > 1) {
            if (fbDireito < 0) RotacaoDuplaEsquerda(node, this->head);
            else RotacaoEsquerda(node, this->head);
        } else if (nodeFb < -1) {
            if (fbEsquerdo > 0) RotacaoDuplaDireita(node, this->head);
            else RotacaoDireita(node, this->head);
        }
    }

    int altura(Node* node) {
        if (node == nullptr) {
            return 0;
        }
        cout << "ALTURA " << node->valor << " " << max(altura(node->filhoEsquerdo), altura(node->filhoDireita)) << endl;
        return 1 + max(altura(node->filhoEsquerdo), altura(node->filhoDireita));
    }
    
    void atualiarFB(Node *node) {
        if (node == nullptr) return;
        
        node->fb = altura(node->filhoDireita) - altura(node->filhoEsquerdo);
        cout << "NODE FB " << node->valor << " " << node->fb << endl;
        if (node->fb > 1 || node->fb < -1) {
            rotacionar(node);
            atualiarFB(node);
        }
        else atualiarFB(node->pai);
    }
     
    void inserir(int v) {
        Node *paiNewNode = Busca(v);
        if (paiNewNode !=nullptr && paiNewNode->valor == v) throw new EAvlError("Elemento já existe na árvore");
        Node *newNode = new Node();
        newNode->valor = v;
        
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

        if (newNode->pai != nullptr) {
            atualiarFB(newNode->pai);
        }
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
                pai = nullptr;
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
            paiMaioresquerda->pai = maiorEsquerda;
            if (filhoDireita->valor == maiorEsquerda->valor) {
                maiorEsquerda->filhoDireita = nullptr;
            } else if (maiorEsquerda->filhoDireita != nullptr) maiorEsquerda->filhoDireita->pai = maiorEsquerda;
            if (filhoesquerdo->valor == maiorEsquerda->valor) {
                maiorEsquerda->filhoEsquerdo = nullptr;
            } else if (maiorEsquerda->filhoEsquerdo != nullptr) maiorEsquerda->filhoEsquerdo->pai = maiorEsquerda;
            
            if (esquerdoMaioresquerda != nullptr) {
                if (paiMaioresquerda->filhoEsquerdo != nullptr) {
                    if (paiMaioresquerda->filhoEsquerdo->valor == maiorEsquerda->valor) { 
                        paiMaioresquerda->filhoEsquerdo = esquerdoMaioresquerda;
                    }
                }
                if (paiMaioresquerda->filhoDireita != nullptr) {
                    if (paiMaioresquerda->filhoDireita->valor == maiorEsquerda->valor) {
                        paiMaioresquerda->filhoDireita = esquerdoMaioresquerda;
                    }
                }
                esquerdoMaioresquerda->pai = paiMaioresquerda;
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
            if (paiMaioresquerda != node) pai = paiMaioresquerda;
            else pai = maiorEsquerda;
        }

        if (pai == node) { //cenário do 20 10 30 3 remove 20
            atualiarFB(this->head);
        } else if (pai != nullptr) {
            if (pai->filhoDireita != nullptr) {
               pai->filhoDireita->fb = 0;
            } 
            atualiarFB(pai);
        } else {
            node->fb = 0;
        }

        delete node;
        this->size--;
    }

};
