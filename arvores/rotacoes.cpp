template <typename Node>
void RotacaoEsquerda(Node *node) {
    Node *newRoot = node->filhoDireita;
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
    leftChildren->pai  = node;

    //Muda filhos
    newRoot->filhoEsquerdo = node;
    node->filhoDireita = leftChildren;
}

template <typename Node>
void RotacaoDireita(Node *node) {
    Node *newRoot = node->filhoEsquerdo;
    Node *rightChildren = newRoot->filhoDireita;

    //Muda referências dos pais
    if (node->pai != nullptr) {
        if (node->pai->filhoEsquerdo == node) {
            node->pai->filhoEsquerdo = newRoot;
        } else {
            node->pai->filhoDireita = newRoot;
        }
        newRoot->pai = node->pai;
    }
    node->pai = newRoot;
    rightChildren->pai = node;

    //Muda filhos
    newRoot->filhoDireita = node;
    node->filhoDireita = rightChildren;
}

template <typename Node>
void RotacaoDuplaEsquerda(Node *node) {
    RotacaoDireita(node->filhoDireita);
    RotacaoEsquerda(node);
}

template <typename Node>
void RotacaoDuplaDireita(Node *node) {
    RotacaoEsquerda(node->filhoEsquerdo);
    RotacaoDireita(node);
}