#ifndef ESTRUTURAS_H
#define ESTRUTURAS_H

#include "Inimigo.h"
#include "Tiro.h"
#include "ItemMunicao.h"

struct ElementoInimigo {
    Inimigo* dado;
    ElementoInimigo* proximo;
};

class FilaInimigos {
private:
    ElementoInimigo* frente;
    ElementoInimigo* tras;
public:
    FilaInimigos();
    ~FilaInimigos();
    void enfileirar(Inimigo* novoInimigo);
    void desenfileirar();
    ElementoInimigo* getFrente();
    bool vazia();
    void removerElementoEspecifico(ElementoInimigo* alvo);
};

struct ElementoTiro {
    Tiro* dado;
    ElementoTiro* proximo;
};

class ListaTiros {
private:
    ElementoTiro* cabeca;
public:
    ListaTiros();
    ~ListaTiros();
    void inserir(Tiro* novoTiro);
    void remover(ElementoTiro* alvo);
    ElementoTiro* getCabeca();
};

struct ElementoItem {
    ItemMunicao* dado;
    ElementoItem* proximo;
};

class ListaItens {
private:
    ElementoItem* cabeca;
public:
    ListaItens();
    ~ListaItens();
    void inserir(ItemMunicao* novoItem);
    void remover(ElementoItem* alvo);
    ElementoItem* getCabeca();
};

#endif