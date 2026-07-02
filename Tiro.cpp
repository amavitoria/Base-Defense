#include "Tiro.h"
#include "Constantes.h"
#include <cmath>
#include <iostream>

using namespace std;

Tiro::Tiro(sf::Vector2f posInicial, sf::Vector2f posAlvo, bool foiInimigo)
    : Entidade(posInicial, sf::Vector2f(6.0f, 6.0f), foiInimigo ? sf::Color::Red : sf::Color::Yellow) {
    
    inimigoDisparou = foiInimigo;
    distanciaPercorrida = 0.0f;

    float dx = posAlvo.x - posInicial.x;
    float dy = posAlvo.y - posInicial.y;
    float hipotenusa = sqrt(dx * dx + dy * dy);

    if (hipotenusa != 0) {
        direcao.x = dx / hipotenusa;
        direcao.y = dy / hipotenusa;
    } 
    else {
        direcao = sf::Vector2f(0.0f, 0.0f);
    }
}

void Tiro::atualizar(float tempo) {
    float passoX = direcao.x * velocidadeTiro * tempo;
    float passoY = direcao.y * velocidadeTiro * tempo;
    
    posicao.x += passoX;
    posicao.y += passoY;

    distanciaPercorrida += sqrt(passoX * passoX + passoY * passoY);
}

bool Tiro::alcancouLimite() {
    return distanciaPercorrida >= alcanceMaxTiro;
}

bool Tiro::ehDoInimigo() {
    return inimigoDisparou;
}