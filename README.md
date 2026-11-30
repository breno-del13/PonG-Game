# 🏓 Pong Game (C++ & Raylib)

Um clone clássico do jogo **Pong** desenvolvido em **C++** utilizando a biblioteca gráfica **Raylib**, com sistema de menu interativo, ajuste dinâmico de velocidade da bola e cores aleatórias a cada partida.

![Gameplay do Pong](screenshots/GamePlay.PNG)

## 🎮 Funcionalidades
- **Menu Interativo:** Iniciar com `ENTER` ou clique do mouse.
- **Controle de Velocidade:** Ajuste a velocidade da bola diretamente no menu (`+` / `-`).
- **Cores Dinâmicas:** Sorteio aleatório de cores para a bola, raquetes e interface a cada rodada.
- **Placar em Tempo Real:** Contagem de vitórias para Player 1 e Player 2.

## 🕹️ Controles
- **Player 1 (Esquerda):** `Seta para Cima` / `Seta para Baixo`
- **Player 2 (Direita):** `W` / `S`
- **Menu:** `ENTER` ou `Clique Esquerdo do Mouse`

## 🛠️ Como Compilar e Executar (Windows / MinGW)
Certifique-se de ter a **Raylib** instalada e execute no terminal:

\`\`\`bash
g++ src/main.cpp -o pong.exe -O1 -Wall -I "C:/raylib/raylib-5.5_win64_mingw-w64/include" -L "C:/raylib/raylib-5.5_win64_mingw-w64/lib" -lraylib -lopengl32 -lgdi32 -lwinmm
\`\`\`

## 🚀 Melhorias Futuras (V2)
Este projeto está funcional em sua versão inicial, mas planejo adicionar novidades em uma futura atualização:

- [ ] Efeitos sonoros (colisão nas raquetes, paredes e pontuação)
- [ ] Modo 1 Jogador (contra CPU / Inteligência Artificial)
- [ ] Aumento progressivo da velocidade da bola durante o rally
- [ ] Tela de fim de partida (Game Over) com opção de revanche


## 👨‍💻 Autor
Desenvolvido por **Breno/breno-del13**
