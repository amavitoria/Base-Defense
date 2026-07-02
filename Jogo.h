#ifndef JOGO_H
#define JOGO_H

#include <SFML/Graphics.hpp>
#include "Estruturas.h"
#include "Jogador.h"
#include "Base.h"

class Jogo {
private:
    sf::RenderWindow janela;
    Jogador* heroi;
    Base* baseMilitar;

    FilaInimigos filaInimigos;
    ListaTiros listaTiros;
    ListaItens listaItens;

    float relogioInimigos;
    float tempoEntreCriacoes;
    float cronometroJogo;
    float tempoParaVencer;
    bool emExecucao;
    
    int nivelDificuldade;

    void lerEventos();
    void atualizarLogica(float tempo);
    void desenharElementos();
    void criarInimigoAleatorio();
    void checarColisoes();
public:
    Jogo();
    ~Jogo();
    void rodar();
};

#endif