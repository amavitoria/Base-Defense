#include "Jogo.h"
#include "Constantes.h"
#include <cstdlib>
#include <ctime>
#include <iostream>

using namespace std;

Jogo::Jogo() {
    srand(static_cast<unsigned>(time(nullptr)));
    janela.create(sf::VideoMode(larguraTela, alturaTela), "Trabalho Final LP1 - Defesa de Base");
    
    baseMilitar = new Base(sf::Vector2f(larguraTela / 2.0f, alturaTela / 2.0f));
    heroi = new Jogador(sf::Vector2f(larguraTela / 2.0f - 60.0f, alturaTela / 2.0f));

    relogioInimigos = 0.0f;
    tempoEntreCriacoes = 3.0f;
    cronometroJogo = 0.0f;
    tempoParaVencer = 60.0f;
    emExecucao = true;
    nivelDificuldade = 1;
}

Jogo::~Jogo() {
    delete heroi;
    delete baseMilitar;
}

void Jogo::criarInimigoAleatorio() {
    sf::Vector2f pos;
    int sorteioBorda = rand() % 4;

    if (sorteioBorda == 0) {
        pos.x = static_cast<float>(rand() % larguraTela);
        pos.y = 0.0f;
    } 
    else if (sorteioBorda == 1) {
        pos.x = static_cast<float>(rand() % larguraTela);
        pos.y = static_cast<float>(alturaTela);
    } 
    else if (sorteioBorda == 2) {
        pos.x = 0.0f;
        pos.y = static_cast<float>(rand() % alturaTela);
    } 
    else {
        pos.x = static_cast<float>(larguraTela);
        pos.y = static_cast<float>(alturaTela);
    }

    filaInimigos.enfileirar(new Inimigo(pos));
}

void Jogo::lerEventos() {
    sf::Event evento;
    while (janela.pollEvent(evento)) {
        if (evento.type == sf::Event::Closed) {
            janela.close();
        }

        if (emExecucao) {
            if (evento.type == sf::Event::MouseButtonPressed && evento.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(janela);
                heroi->definirDestino(janela.mapPixelToCoords(mousePos));
            }
            if (evento.type == sf::Event::KeyPressed && evento.key.code == sf::Keyboard::Q) {
                if (heroi->getMunicao() > 0) {
                    sf::Vector2i mousePos = sf::Mouse::getPosition(janela);
                    sf::Vector2f alvo = janela.mapPixelToCoords(mousePos);
                    
                    listaTiros.inserir(new Tiro(heroi->getPosicao(), alvo, false));
                    heroi->gastarBalas(1);
                }
            }
        }
    }
}

void Jogo::checarColisoes() {
    ElementoTiro* nProj = listaTiros.getCabeca();
    while (nProj != nullptr) {
        ElementoTiro* proximoProj = nProj->proximo;
        bool apagouTiro = false;

        if (nProj->dado->ehDoInimigo()) {
            if (nProj->dado->getCaixaColisao().intersects(heroi->getCaixaColisao())) {
                heroi->tomarDano(10);
                apagouTiro = true;
            } else if (nProj->dado->getCaixaColisao().intersects(baseMilitar->getCaixaColisao())) {
                baseMilitar->receberDano(1);
                apagouTiro = true;
            }
        } 
        else {
            ElementoInimigo* nInim = filaInimigos.getFrente();
            while (nInim != nullptr) {
                ElementoInimigo* proximoInim = nInim->proximo;
                if (nProj->dado->getCaixaColisao().intersects(nInim->dado->getCaixaColisao())) {
                    listaItens.inserir(new ItemMunicao(nInim->dado->getPosicao()));
                    filaInimigos.removerElementoEspecifico(nInim);
                    apagouTiro = true;
                    break;
                }
                nInim = proximoInim;
            }
        }

        if (apagouTiro || nProj->dado->alcancouLimite()) {
            listaTiros.remover(nProj);
        }
        nProj = proximoProj;
    }

    ElementoItem* nItem = listaItens.getCabeca();
    while (nItem != nullptr) {
        ElementoItem* proximoItem = nItem->proximo;
        if (heroi->getCaixaColisao().intersects(nItem->dado->getCaixaColisao())) {
            heroi->recarregar(nItem->dado->getQuantidadeBalas());
            listaItens.remover(nItem);
        } 
        else if (nItem->dado->sumiu()) {
            listaItens.remover(nItem);
        }
        nItem = proximoItem;
    }
}

void Jogo::atualizarLogica(float tempo) {
    if (!emExecucao) return;

    cronometroJogo += tempo;
    if (cronometroJogo >= tempoParaVencer) {
        emExecucao = false;
        cout << "Parabens! Voce venceu o jogo!\n";
        return;
    }

    if (heroi->getVida() <= 0 || baseMilitar->foiDestruida()) {
        emExecucao = false;
        cout << "Fim de Jogo! A base ou o heroi foi destruido.\n";
        return;
    }

    heroi->atualizar(tempo);
    baseMilitar->atualizar(tempo);

    int nivelAnterior = nivelDificuldade;

    if (cronometroJogo < 20.0f) {
        nivelDificuldade = 1;
        tempoEntreCriacoes = 3.0f;
    } 
    else if (cronometroJogo < 40.0f) {
        nivelDificuldade = 2;
        tempoEntreCriacoes = 2.0f;
    } 
    else {
        nivelDificuldade = 3;
        tempoEntreCriacoes = 1.0f;
    }

    if (nivelDificuldade != nivelAnterior) {
        cout << "DIFICULDADE AUMENTOU! Voce esta no Nivel: " << nivelDificuldade << endl;
    }

    relogioInimigos += tempo;
    if (relogioInimigos >= tempoEntreCriacoes) {
        criarInimigoAleatorio();
        relogioInimigos = 0.0f;
    }

    ElementoInimigo* nInim = filaInimigos.getFrente();
    while (nInim != nullptr) {
        nInim->dado->moverEAtirar(tempo, heroi->getPosicao(), listaTiros, nivelDificuldade);
        nInim = nInim->proximo;
    }

    ElementoTiro* nProj = listaTiros.getCabeca();
    while (nProj != nullptr) {
        nProj->dado->atualizar(tempo);
        nProj = nProj->proximo;
    }

    ElementoItem* nItem = listaItens.getCabeca();
    while (nItem != nullptr) {
        nItem->dado->atualizar(tempo);
        nItem = nItem->proximo;
    }

    checarColisoes();
}

void Jogo::desenharElementos() {
    janela.clear(sf::Color(40, 40, 40));

    baseMilitar->desenhar(janela);
    heroi->desenhar(janela);

    ElementoInimigo* nInim = filaInimigos.getFrente();
    while (nInim != nullptr) { 
        nInim->dado->desenhar(janela); 
        nInim = nInim->proximo; 
    }

    ElementoTiro* nProj = listaTiros.getCabeca();
    while (nProj != nullptr) { 
        nProj->dado->desenhar(janela); 
        nProj = nProj->proximo; 
    }

    ElementoItem* nItem = listaItens.getCabeca();
    while (nItem != nullptr) { 
        nItem->dado->desenhar(janela); 
        nItem = nItem->proximo; 
    }

    janela.display();
}

void Jogo::rodar() {
    sf::Clock relogioGeral;
    while (janela.isOpen()) {
        float tempoDecorrido = relogioGeral.restart().asSeconds();
        lerEventos();
        atualizarLogica(tempoDecorrido);
        desenharElementos();
    }
}