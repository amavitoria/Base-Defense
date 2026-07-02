#include "Base.h"
#include "Constantes.h"
#include <iostream>

using namespace std;

Base::Base(sf::Vector2f posInicial): Entidade(posInicial, sf::Vector2f(80.0f, 80.0f), sf::Color(120, 120, 120)) {
    vidaMaxima = 50;
    vida = vidaMaxima;
    relogioRegeneracao = 0.0f;
}

void Base::receberDano(int quantidade) {
    vida -= quantidade;
    if (vida < 0) vida = 0;
}

void Base::atualizar(float tempo) {
    if (vida < vidaMaxima) {
        relogioRegeneracao += tempo;
        if (relogioRegeneracao >= tempoRegenBase) {
            vida += 1;
            relogioRegeneracao = 0.0f;
        }
    }
}

int Base::getVida() { 
    return vida; 
}
bool Base::foiDestruida() { 
    return vida <= 0; 
}