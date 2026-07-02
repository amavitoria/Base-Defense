#include "Inimigo.h"
#include "Constantes.h"
#include "Estruturas.h"
#include "Tiro.h"
#include <cmath>
#include <iostream>

using namespace std;

Inimigo::Inimigo(sf::Vector2f posInicial)
    : Entidade(posInicial, sf::Vector2f(18.0f, 18.0f), sf::Color::Magenta) {
    relogioTiro = 0.0f;
}

void Inimigo::atualizar(float tempo) {}

void Inimigo::moverEAtirar(float tempo, sf::Vector2f posAlvo, ListaTiros& tirosDoJogo, int nivelAtual) {
    float dx = posAlvo.x - posicao.x;
    float dy = posAlvo.y - posicao.y;
    float distancia = sqrt(dx * dx + dy * dy);

    float velocidadeCalculada = velocidadeInimigoBase;
    if (nivelAtual == 2) {
        velocidadeCalculada = velocidadeInimigoBase * 1.3f;
    } 
    else if (nivelAtual == 3) {
        velocidadeCalculada = velocidadeInimigoBase * 1.6f;
    }

    if (distancia > 5.0f) {
        posicao.x += (dx / distancia) * velocidadeCalculada * tempo;
        posicao.y += (dy / distancia) * velocidadeCalculada * tempo;
    }

    relogioTiro += tempo;
    if (relogioTiro >= 1.5f) {
        tirosDoJogo.inserir(new Tiro(posicao, posAlvo, true));
        relogioTiro = 0.0f;
    }
}