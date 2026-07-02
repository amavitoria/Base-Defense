#include "Entidade.h"
#include <iostream>

using namespace std;

Entidade::Entidade(sf::Vector2f posInicial, sf::Vector2f tamanho, sf::Color cor) {
    posicao = posInicial;
    corpo.setSize(tamanho);
    corpo.setOrigin(tamanho.x / 2.0f, tamanho.y / 2.0f);
    corpo.setPosition(posicao);
    corpo.setFillColor(cor);
}

void Entidade::desenhar(sf::RenderWindow& janela) {
    corpo.setPosition(posicao);
    janela.draw(corpo);
}

sf::Vector2f Entidade::getPosicao() {
    return posicao;
}

sf::FloatRect Entidade::getCaixaColisao() {
    return corpo.getGlobalBounds();
}