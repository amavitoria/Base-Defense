#ifndef ENTIDADE_H
#define ENTIDADE_H

#include <SFML/Graphics.hpp>

class Entidade {
protected:
    sf::Vector2f posicao;
    sf::RectangleShape corpo;
public:
    Entidade(sf::Vector2f posInicial, sf::Vector2f tamanho, sf::Color cor);
    virtual ~Entidade() {}

    virtual void atualizar(float tempo) = 0;
    void desenhar(sf::RenderWindow& janela);

    sf::Vector2f getPosicao();
    sf::FloatRect getCaixaColisao();
};

#endif