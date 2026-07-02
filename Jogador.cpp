#include "Jogador.h"
#include "Constantes.h"
#include <cmath>
#include <iostream>

using namespace std;

Jogador::Jogador(sf::Vector2f posInicial)
    : Entidade(posInicial, sf::Vector2f(20.0f, 20.0f), sf::Color::Blue) {
    destino = posInicial;
    estaMovendo = false;
    vida = 100;
    municao = 30;
}

void Jogador::definirDestino(sf::Vector2f novoDestino) {
    destino = novoDestino;
    estaMovendo = true;
}

void Jogador::atualizar(float tempo) {
    if (!estaMovendo) return;

    float dx = destino.x - posicao.x;
    float dy = destino.y - posicao.y;
    float distancia = sqrt(dx * dx + dy * dy);

    if (distancia < 3.0f) {
        posicao = destino;
        estaMovendo = false;
    } else {
        posicao.x += (dx / distancia) * velocidadeJogador * tempo;
        posicao.y += (dy / distancia) * velocidadeJogador * tempo;
    }
}

void Jogador::tomarDano(int quantidade) {
    vida -= quantidade;
    if (vida < 0) vida = 0;
}

void Jogador::recarregar(int quantidade) {
    municao += quantidade;
    municao += quantidade;
}

int Jogador::getVida() { return vida; }
int Jogador::getMunicao() { return municao; }
void Jogador::gastarBalas(int qtd) { municao -= qtd; }