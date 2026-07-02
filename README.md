# Projeto Final de LP1

## Descrição
Este projeto apresenta um jogo simples em C++ que combina programação estruturada e lógica de jogos. O objetivo é demonstrar a construção de um sistema interativo com menu, controle do jogador, inimigos, pontuação, estados de jogo e progressão de nível.

## Recursos implementados
- Menu inicial com opções: iniciar jogo, ver instruções e sair.
- Controle do jogador com movimentação e interação básica.
- Inimigos com comportamento simples e colisões.
- Sistema de pontuação e detecção de vitória/derrota.
- Exibição de informações na tela durante o jogo: vidas, nível atual, pontuação.
- Recurso extra de mudança de nível, aumentando a dificuldade ao avançar.

## Estrutura do projeto e conceitos utilizados
### Menu e navegação
- Funções para exibir o menu e receber a escolha do usuário.
- Condicionais para definir ações com base na opção selecionada.
- Laço principal para manter o programa ativo até o usuário escolher sair.

### Inicialização do jogo
- Variáveis e estruturas para armazenar o estado do jogador, inimigos e pontuação.
- Inicialização de valores de vida, nível e contadores.
- Uso de vetores ou arrays para gerir múltiplos inimigos.

### Atualização do jogo
- Funções responsáveis por ler entrada do jogador e atualizar posições.
- Lógica de colisões entre jogador e inimigos.
- Atualização de pontuação e vidas de acordo com eventos do jogo.
- Condicionais para verificar vitória, derrota e mudança de nível.

### Renderização e feedback visual
- Impressão de informações na tela a cada ciclo: vidas, nível, pontuação e instruções básicas.
- Mensagens de estado do jogo, como "Game Over" e "Nível concluído".
- Uso de loops para redesenhar o estado atual do jogo continuamente.

### Mudança de nível (recurso extra)
- Critérios de avanço baseados em pontuação ou eliminação de inimigos.
- Alteração da dificuldade entre níveis: mais inimigos ou movimento mais rápido.
- Reinicialização parcial do estado do jogo para o próximo nível.
- Feedback ao jogador indicando que um novo nível foi iniciado.

## Como compilar
1. Abra o terminal ou prompt de comando.
2. Navegue até a pasta do projeto.
3. No Visual Studio Code, use o atalho Ctrl+Shift+B para compilar/rodar a tarefa de build configurada.
4. Clique duas vezes no arquivo do projeto a partir do explorador de arquivos do windows
5. Durante o jogo, acompanhe suas vidas, pontuação e nível atual.
6. Ao cumprir os critérios de avanço, o jogo muda para o próximo nível automaticamente.

