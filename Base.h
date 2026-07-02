#ifndef BASE_H
#define BASE_H

#include "Entidade.h"

class Base : public Entidade {
private:
    int vida;
    int vidaMaxima;
    float relogioRegeneracao;
public:
    Base(sf::Vector2f posInicial);
    void atualizar(float tempo) override;
    void receberDano(int quantidade);
    
    int getVida();
    bool foiDestruida();
};

#endif