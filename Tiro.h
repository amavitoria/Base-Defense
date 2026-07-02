#ifndef TIRO_H
#define TIRO_H

#include "Entidade.h"

class Tiro : public Entidade {
private:
    sf::Vector2f direcao;
    float distanciaPercorrida;
    bool inimigoDisparou;
public:
    Tiro(sf::Vector2f posInicial, sf::Vector2f posAlvo, bool foiInimigo);
    void atualizar(float tempo) override;
    bool alcancouLimite();
    bool ehDoInimigo();
};

#endif