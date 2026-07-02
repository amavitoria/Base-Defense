#ifndef ITEMMUNICAO_H
#define ITEMMUNICAO_H

#include "Entidade.h"

class ItemMunicao : public Entidade {
private:
    float tempoRestante;
    int quantidadeBalas;
public:
    ItemMunicao(sf::Vector2f posInicial);
    void atualizar(float tempo) override;
    bool sumiu();
    int getQuantidadeBalas();
};

#endif