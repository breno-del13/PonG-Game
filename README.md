# 🏓 Pong Game

![Gameplay](screenshots/GamePlay.PNG)

Uma recriação do clássico Pong desenvolvida em C++ utilizando a biblioteca Raylib, com modos de jogo, inteligência artificial, personalização de cores e efeitos sonoros.

## 🎮 Funcionalidades

- Modo 1V1.
- Modo contra o computador.
- Ajuste de velocidade da bola.
- Aceleração progressiva.
- Personalização de cores.
- Sistema de pontuação.
- Música e efeitos sonoros.
- Tela cheia e adaptação ao redimensionamento da janela.

## 🕹️ Controles

| Tecla | Ação |
|---|---|
| ↑ / ↓ | Jogador 1 |
| W / S | Jogador 2 |
| Mouse | Interação com o menu |
| F11 | Tela cheia |
| ESC | Sair |

## 🛠️ Tecnologias

- C++
- Raylib
- MSYS2 UCRT64

## ⚙️ Compilação e execução

```bash
g++ src/main.cpp -I"./raylib_src/src" -L"./raylib_src/src" -lraylib -lopengl32 -lgdi32 -lwinmm -o ./bin/PongGame.exe && ./bin/PongGame.exe
```

## 🎮 Em jogo

![Pong Game](screenshots/screenshotG.PNG)

## 👨‍💻 Autor

Desenvolvido por Breno.

GitHub: [breno-del13](https://github.com/breno-del13)
