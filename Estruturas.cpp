#include "Estruturas.h"
#include <iostream>

using namespace std;

FilaInimigos::FilaInimigos() {
    frente = nullptr;
    tras = nullptr;
}

FilaInimigos::~FilaInimigos() {
    while (!vazia()) {
        desenfileirar();
    }
}

bool FilaInimigos::vazia() {
    return frente == nullptr;
}

void FilaInimigos::enfileirar(Inimigo* novoInimigo) {
    ElementoInimigo* novo = new ElementoInimigo();
    novo->dado = novoInimigo;
    novo->proximo = nullptr;
    if (vazia()) {
        frente = novo;
        tras = novo;
    } 
    else {
        tras->proximo = novo;
        tras = novo;
    }
}

void FilaInimigos::desenfileirar() {
    if (vazia()) return;
    ElementoInimigo* temp = frente;
    frente = frente->proximo;
    if (frente == nullptr) {
        tras = nullptr;
    }
    delete temp->dado;
    delete temp;
}

ElementoInimigo* FilaInimigos::getFrente() {
    return frente;
}

void FilaInimigos::removerElementoEspecifico(ElementoInimigo* alvo) {
    if (vazia() || alvo == nullptr) return;
    
    if (frente == alvo) {
        frente = frente->proximo;
        if (frente == nullptr) tras = nullptr;
        delete alvo->dado;
        delete alvo;
        return;
    }
    
    ElementoInimigo* atual = frente;
    while (atual->proximo != nullptr && atual->proximo != alvo) {
        atual = atual->proximo;
    }
    
    if (atual->proximo == alvo) {
        atual->proximo = alvo->proximo;
        if (alvo == tras) tras = atual;
        delete alvo->dado;
        delete alvo;
    }
}

ListaTiros::ListaTiros() {
    cabeca = nullptr;
}

ListaTiros::~ListaTiros() {
    while (cabeca != nullptr) {
        ElementoTiro* temp = cabeca;
        cabeca = cabeca->proximo;
        delete temp->dado;
        delete temp;
    }
}

void ListaTiros::inserir(Tiro* novoTiro) {
    ElementoTiro* novo = new ElementoTiro();
    novo->dado = novoTiro;
    novo->proximo = cabeca;
    cabeca = novo;
}

void ListaTiros::remover(ElementoTiro* alvo) {
    if (cabeca == nullptr || alvo == nullptr) return;
    if (cabeca == alvo) {
        cabeca = cabeca->proximo;
        delete alvo->dado;
        delete alvo;
        return;
    }
    ElementoTiro* atual = cabeca;
    while (atual->proximo != nullptr && atual->proximo != alvo) {
        atual = atual->proximo;
    }
    if (atual->proximo == alvo) {
        atual->proximo = alvo->proximo;
        delete alvo->dado;
        delete alvo;
    }
}

ElementoTiro* ListaTiros::getCabeca() {
    return cabeca;
}

ListaItens::ListaItens() {
    cabeca = nullptr;
}

ListaItens::~ListaItens() {
    while (cabeca != nullptr) {
        ElementoItem* temp = cabeca;
        cabeca = cabeca->proximo;
        delete temp->dado;
        delete temp;
    }
}

void ListaItens::inserir(ItemMunicao* novoItem) {
    ElementoItem* novo = new ElementoItem();
    novo->dado = novoItem;
    novo->proximo = cabeca;
    cabeca = novo;
}

void ListaItens::remover(ElementoItem* alvo) {
    if (cabeca == nullptr || alvo == nullptr) return;
    if (cabeca == alvo) {
        cabeca = cabeca->proximo;
        delete alvo->dado;
        delete alvo;
        return;
    }
    ElementoItem* atual = cabeca;
    while (atual->proximo != nullptr && atual->proximo != alvo) {
        atual = atual->proximo;
    }
    if (atual->proximo == alvo) {
        atual->proximo = alvo->proximo;
        delete alvo->dado;
        delete alvo;
    }
}

ElementoItem* ListaItens::getCabeca() {
    return cabeca;
}