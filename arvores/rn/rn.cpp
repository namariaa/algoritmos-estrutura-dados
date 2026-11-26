#include <iostream>
#include "./ERnError.cpp"
#include "../rotacoes.cpp"
#include "../busca.cpp"

using namespace std;

namespace Coloracao 
{
    enum class Cor {
        Rubro,
        Negro
    };
}

using namespace Coloracao;

class RubroNegra {
    
    struct Node {
        int valor;
        Node *filhoDireito;
        Node *filhoEsquerdo;
        Node *pai;
        Cor cor;
    };

    Node *nulo;
    Node *head;
    using enum Coloracao::Cor;
    
    RubroNegra() {
        this->nulo->cor = Negro;
        this->head = nulo;
    }

    void Inserir(int valor) {
        Node *paiNewNode = Busca(valor, this->head);
        Node *avoNewNode = paiNewNode->pai;
        Node *tioNewNode = nullptr;
        if (paiNewNode !=nullptr && paiNewNode->valor == valor) throw new ERnError("Elemento já existe na árvore");
        if (paiNewNode != nullptr && avoNewNode != nullptr) {
            if (avoNewNode->filhoEsquerdo == paiNewNode) tioNewNode = avoNewNode->filhoDireito;
            else tioNewNode = avoNewNode->filhoEsquerdo;
        }
        Node *newNode = new Node();
        newNode->valor = valor;
        newNode->filhoDireito = nulo;
        newNode->filhoEsquerdo = nulo;
        newNode->cor = Rubro;
        
        if (this->head == nullptr) {
            newNode->pai = nullptr;
            this->head = newNode;
        } else {
            newNode->pai = paiNewNode;
        }

        // CASO 1 - Se meu pai é negro e eu sou rubro tá safe

        // CASO 2 - Pai é rubro
        if (paiNewNode->cor == Rubro) {
            if (paiNewNode == head){ 
                paiNewNode->cor = Negro;
                return;
            }
            // CASO 2.1 - Tio rubro
            if (tioNewNode != nullptr && tioNewNode->cor == Rubro) {
                paiNewNode->cor = Negro;
                tioNewNode->cor = Negro;
                avoNewNode->cor = Rubro;
                return;
            }
            // CASO 2.2 - Tio negro
            // CASO 2.2.1
            if ((paiNewNode->filhoEsquerdo != nullptr && paiNewNode->filhoEsquerdo == newNode)
            && avoNewNode->filhoEsquerdo != nullptr && avoNewNode->filhoEsquerdo == paiNewNode) {
                RotacaoDireita(avoNewNode, this->head);
                paiNewNode->cor = Negro;
                avoNewNode->cor = Rubro;
            } else if ((paiNewNode->filhoDireito != nullptr && paiNewNode->filhoDireito == newNode)
            && avoNewNode->filhoDireito != nullptr && avoNewNode->filhoDireito == paiNewNode) {
                RotacaoEsquerda(avoNewNode, this->head);
                paiNewNode->cor = Negro;
                avoNewNode->cor = Rubro;
            }

            //CASO 2.2.2
            if ((paiNewNode->filhoEsquerdo != nullptr && paiNewNode->filhoEsquerdo == newNode)
            && avoNewNode->filhoDireito != nullptr && avoNewNode->filhoDireito == paiNewNode) {
                RotacaoDuplaEsquerda(avoNewNode, this->head);
                newNode->cor = Negro;
                avoNewNode->cor = Rubro;
            } else if ((paiNewNode->filhoDireito != nullptr && paiNewNode->filhoDireito == newNode)
            && avoNewNode->filhoEsquerdo != nullptr && avoNewNode->filhoEsquerdo == paiNewNode) {
                RotacaoDuplaDireita(avoNewNode, this->head);
                newNode->cor = Negro;
                avoNewNode->cor = Rubro;
            }

        }
        //
    }
    
};