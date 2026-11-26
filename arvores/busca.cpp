template <typename Node>
Node *Busca(int valor, Node *&head) {
    if (head != nullptr) {
        Node *node = head;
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