#ifndef JOGADOR_H
#define JOGADOR_H

#include "Entidade.h"

class Jogador : public Entidade {
private:
    sf::Vector2f destino;
    bool estaMovendo;
    int vida;
    int municao;
public:
    Jogador(sf::Vector2f posInicial);
    void atualizar(float tempo) override;
    void definirDestino(sf::Vector2f novoDestino);
    void tomarDano(int quantidade);
    void recarregar(int quantidade);
    
    int getVida();
    int getMunicao();
    void gastarBalas(int qtd);
};

#endif