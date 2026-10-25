template <typename Node>
void RotacaoEsquerda(Node *node, Node *&head) {
    Node *newRoot = node->filhoDireita;
    if (head == node) head = newRoot;
    Node *leftChildren = newRoot->filhoEsquerdo;
    
    //Muda referências dos pais
    if (node->pai != nullptr) {
        if (node->pai->filhoEsquerdo == node) {
            node->pai->filhoEsquerdo = newRoot;
        } else {
            node->pai->filhoDireita = newRoot;
        }
        newRoot->pai = node->pai;
    } else {
        newRoot->pai = nullptr;
    }
    node->pai = newRoot;
    if (leftChildren != nullptr) {
        leftChildren->pai  = node;
    }

    //Muda filhos
    newRoot->filhoEsquerdo = node;
    node->filhoDireita = leftChildren;
}

template <typename Node>
void RotacaoDireita(Node *node, Node *&head) {
    Node *newRoot = node->filhoEsquerdo;
    if (head == node) head = newRoot;
    Node *rightChildren = newRoot->filhoDireita;

    //Muda referências dos pais
    if (node->pai != nullptr) {
        if (node->pai->filhoEsquerdo == node) {
            node->pai->filhoEsquerdo = newRoot;
        } else {
            node->pai->filhoDireita = newRoot;
        }
        newRoot->pai = node->pai;
    } else {
        newRoot->pai = nullptr;
    }
    node->pai = newRoot;
    if (rightChildren != nullptr) {
        rightChildren->pai = node;
    }

    //Muda filhos
    newRoot->filhoDireita = node;
    node->filhoEsquerdo = rightChildren;
}

template <typename Node>
void RotacaoDuplaEsquerda(Node *node, Node *&head) {
    RotacaoDireita(node->filhoDireita, head);
    RotacaoEsquerda(node, head);
}

template <typename Node>
void RotacaoDuplaDireita(Node *node, Node *&head) {
    RotacaoEsquerda(node->filhoEsquerdo, head);
    RotacaoDireita(node, head);
}
