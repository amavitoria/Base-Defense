#ifndef INIMIGO_H
#define INIMIGO_H

#include "Entidade.h"

class ListaTiros;

class Inimigo : public Entidade {
private:
    float relogioTiro;
public:
    Inimigo(sf::Vector2f posInicial);
    void atualizar(float tempo) override;
    void moverEAtirar(float tempo, sf::Vector2f posAlvo, ListaTiros& tirosDoJogo, int nivelAtual);
};

#endif