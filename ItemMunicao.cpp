#include "ItemMunicao.h"
#include <cstdlib>
#include <iostream>

using namespace std;

ItemMunicao::ItemMunicao(sf::Vector2f posInicial)
    : Entidade(posInicial, sf::Vector2f(12.0f, 12.0f), sf::Color::Green) {
    tempoRestante = 7.0f;
    quantidadeBalas = rand() % 5 + 3;
}

void ItemMunicao::atualizar(float tempo) {
    tempoRestante -= tempo;
}

bool ItemMunicao::sumiu() {
    return tempoRestante <= 0.0f;
}

int ItemMunicao::getQuantidadeBalas() {
    return quantidadeBalas;
}