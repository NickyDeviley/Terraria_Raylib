# Terraria_Raylib

Este projeto consiste no desenvolvimento de um jogo inspirado em Terraria utilizando C++ e a biblioteca Raylib, incorporando recursos autorais (como assets, músicas e efeitos sonoros). O objetivo central é estudar desenvolvimento de jogos desde fundamentos até técnicas mais avançadas.

## Dia 008: Geração do subterrâneo iniciada, desenho do jogador e tiles na tela adaptável ao tamanho da janela.

![Day_008_gif](./ProgressImages/Day008.gif)

## Lista:

✅ GameLoop, taxa fixa (60FPS, 120UPS);

✅ Input/Movimentação do jogador;

✅ Renderizar um tile, adicionar hitbox;

✅ TileGrid (array de tiles que representa o mapa);

✅ Carregar mundo de um arquivo;

✅ Câmera;

✅ Hitbox por aproximação;

✅ Ler informações dos tiles de um TXT;

✅ Geração procedural da superfície;

✅ Sprites de blocos;

✅ Atualização do input/movimentação (utilizar bits para verificar estados das teclas, jogador se move baseado no UPS);

✅ Geração procedural do subterrâneo;

⏳ Geração procedural das cavernas;

⏳ Ajuste/limitação da câmera nas bordas do mundo;

⏳ Gravidade;

⏳ Quebrar e colocar blocos;

⏳ User Interface/Inventário;

⏳ coletar blocos;

⏳ Minérios;

⏳ Sistema de Crafting;

⏳ Ferramentas e armas;

⏳ Salvar mundo em um arquivo;

⏳ Blocos de grama se espalham;

⏳ Adicionar mais variedade de tiles;

⏳ Geração procedural do inferno;

⏳ NPCs, Monstros, chefes;

## Próximo passo:

Geração procedural das cavernas;

## Referência:

Utilizei um molde de projeto onde o Raylib já estava vinculado ao Cmake para ser buildado junto ao jogo. Este modelo foi distribuído de forma gratuita pelo dono do canal LowLevelGameDev: https://www.youtube.com/@lowlevelgamedev9330/featured).

Caso tenha interesse em utilizar este ou outros modelos, sinta-se a vontade para acessar o seguinte video: https://www.youtube.com/watch?v=FrVABOhRyQg&t.

## Conceitos e Tecnologias aplicados:

Linguagem C/C++;

Biblioteca Raylib;

Pixel Art;

Manipulação de memória (Malloc, Free);

Operações bitwise (bit a bit);

Cálculos para jogos 2D (índice 2D -> índice 1D, Câmera, hitbox AABB);

Geração procedural de mundos 2D;

Leitura de Arquivos (fopen, sscanf, fclose);

Entradas do usuário;

Estruturas de Dados (Arrays, Vector, iterator).

## Pré-requisitos:

    Linguagem / Padrão: C++ (compatível com CMake).

    Build System: CMake.

    IDE: Visual Studio (ou outro ambiente compatível com CMake e C++).

    Biblioteca: Raylib.

## Instalação/Uso:

### Clone este repositório em sua máquina local:
    
    git clone https://github.com/NickyDeviley/Terraria_Raylib.git

### Certifique-se de que a Raylib e o CMake estão instalados e acessíveis no seu ambiente.

### Abra a pasta do projeto no Visual Studio (com suporte a projetos CMake) ou gere os arquivos de solução/build via CMake:
    
    cmake -B build
    cmake --build build

### Comandos

  - Movimento do jogador: W (Cima), A (Esquerda), S (Baixo), D (Direita), P (Desliga/Liga Hitbox);

## Tecnologias:

    C++;
    Raylib;
    CMake;
    Visual Studio;
    Aseprite.

Licença:
MIT License
