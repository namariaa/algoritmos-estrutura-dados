#include <queue>

template <typename Node>

void imprimirNivel(Node *&head) {
    if (head != nullptr) {
        queue<Node*> fila;
        fila.push(head);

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