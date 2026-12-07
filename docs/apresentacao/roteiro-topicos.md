# Roteiro da apresentação final — versão em tópicos

Rail Rush · INF01047 2026/2 · 07 e 09/12/2026 · máximo 10 minutos · total previsto 9 min 40 s

Por slide: o que precisa ser dito, o número a citar, a demo e o tempo. A fala fica com a dupla.
Deck: https://claude.ai/artifact/ArZHWCZMndh1ddtqHjMpWv · demos: `bash tests/run_demo.sh` (fechar a janela = próxima demo).

| # | Slide | Tempo | Demo |
|---|---|---|---|
| 1 | Capa | 0:20 | — (demo 1 aberta atrás) |
| 2 | O jogo | 1:00 | 1 `demo_menu` |
| 3 | Arquitetura | 0:50 | — |
| 4 | Matrizes e câmeras | 1:30 | 2 `demo_curve_tunnel`, 3 `demo_free_camera` |
| 5 | Iluminação, sombras, texturas | 1:00 | continua a 3 |
| 6 | Colisões | 1:10 | 4 `demo_ramp_roof` |
| 7 | Bézier e partículas | 1:00 | 5 `demo_powerups_pig` |
| 8 | Animação esquelética e GUI | 1:10 | 6 `demo_death` |
| 9 | Uso de IA e testes | 1:20 | — |
| 10 | Encerramento | 0:20 | — |

## 1. Capa — 0:20
- Nomes da dupla; Rail Rush; OpenGL 3.3, matrizes/câmeras/colisões próprias.
- Avisar que a demo é ao vivo.

## 2. O jogo — 1:00 · `demo_menu`
- Inspirado no Subway Surfers.
- Frase: "corra pelos trilhos, desvie dos trens e junte moedas".
- 3 faixas, pular, rolar; acelera com o tempo; trechos de 30 m, sempre uma faixa livre.
- Na janela: mouse em "Personagem" (guri/guria) e "Jogar"; jogar ~20 s.
- Pontos = distância + moedas; citar ímã, tênis, x2 e cofrinho.

## 3. Arquitetura — 0:50
- Um módulo por parte do jogo: track (pista), game (regras, jogador, obstáculos, pontos), collisions
  (intersecções), camera, bezier, particles, skeleton/player_pose; main.cpp e shaders desenham.
- A cada quadro: teclas → Game::Update(dt) → câmera → desenho a partir do estado.
- Coordenadas de pista (lateral, altura, s): o jogo pensa em linha reta, o desenho converte para o mundo com
  as curvas; colisão igual na reta e na curva.

## 4. Matrizes e câmeras — 1:30 · `demo_curve_tunnel` → `demo_free_camera`
- Matrix_Camera_View, Matrix_Perspective, Matrix_Orthographic; nenhuma função de matriz da GLM/GLU.
- Câmera 1 look-at em 3ª pessoa: 6 m atrás, 3,5 m acima, suavização 1 − e^(−6Δt).
- Na demo 2 (~16 s, sozinha): troca de faixa na curva; túnel → câmera desce a 2,2 m e chega a 4 m, cena
  escurece; volta ao sair.
- Demo 3: câmera livre (C), jogo congelado, WASD/Espaço/Shift a 10 m/s, mouse gira.
- Encostar no trem: a câmera é uma esfera de colisão e desliza (não atravessa).

## 5. Iluminação, sombras, texturas — 1:00 · continua a 3
- Blinn-Phong (ambiente + difusa + especular) em tudo; sol + 8 luzes pontuais mais próximas.
- Phong por fragmento; Gouraud por vértice nas moedas.
- Shadow mapping: mapa 4096², projeção ortográfica do sol, PCF de 12 amostras.
- 12 imagens de textura; UV em metros, nada esticado nem nas curvas (mostrar muro e tijolo de perto).
- Sair com C e rolar sob a barreira alta (~45 m à frente).

## 6. Colisões — 1:10 · `demo_ramp_roof`
- Tudo em collisions.cpp, cada teste com propósito.
- AABB × AABB com caixa varrida → fim de jogo (sem atravessar em quadro lento).
- Esfera × AABB → coleta; esfera × esfera → alcance do ímã.
- Demo (~8 s, sozinha): rampa (altura sob os pés), teto do trem vira chão, pulo de teto em teto, rola e pula
  barreiras. Pausa no fim (P continua).

## 7. Bézier e partículas — 1:00 · `demo_powerups_pig`
- Cofrinho → porco voador em Bézier cúbica; fórmula no slide.
- Pontos de controle relativos ao jogador; t += Δt / 4 s; derivada orienta o porco.
- Solta ~26 moedas que caem com gravidade.
- Extra 1, partículas: 30 por moeda, 80 por power-up, billboards aditivos, pool fixo de 512.
- Mostrar o ímã puxando moedas e o HUD com os tempos. Pausa no fim do voo.

## 8. Animação esquelética e GUI — 1:10 · `demo_death`
- 23 juntas, hierarquia pai → filho; global = pai × local (T·R·S); matemática nossa.
- Clipes KayKit (corrida, pulo, desvio, morte) misturados com slerp; skinning no vertex shader.
- Cambalhota procedural.
- Demo (~5 s): bate no trem no ar → animação de morte → janela de fim de jogo.
- Extra 2, GUI (ImGui): menu, escolha de personagem, pausa, HUD, fim de jogo. Enter = corrida nova.

## 9. Uso de IA e testes — 1:20
- Ferramenta: Claude Code (só ela; sem números de commits).
- Ajudou em: planejamento (plano em fases), código (pista, colisões, câmeras, shaders, partículas, animação
  esquelética), modelos procedurais, depuração (colisão, Z-fighting, build), demos e deck.
- Os testes foram criados por causa da IA: para ela não alucinar nem quebrar o que já funcionava; mudança só
  entrava com tudo passando.
- 190 testes de lógica com assert, sem abrir o jogo (ex.: sempre há faixa passável).
- 49 cenários E2E no executável real (teclas injetadas, screenshots, glGetError); 6 são as demos de hoje.
- Se perguntarem: cenário mais pesado em 11 ms por quadro, falha acima de 16 ms.

## 10. Encerramento — 0:20
- Agradecer; perguntas.

## Plano B
- Laboratório não roda → notebook da dupla no projetor.
- Nada roda → só o deck: cada slide de demo tem a screenshot real da mesma demo ("nesta imagem…").
- Demo travou → fechar a janela (vai para a próxima) ou `Ctrl+C` e `bash tests/run_demo.sh <n>`.
