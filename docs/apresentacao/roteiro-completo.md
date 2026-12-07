# Roteiro da apresentação final — versão completa

Rail Rush · INF01047 2026/2 · 07 e 09/12/2026 · máximo 10 minutos

Texto corrido por slide, para ler, adaptar ou só usar de referência. A divisão da fala fica com a dupla
(decidida na hora). Tempo total previsto: **9 min 40 s**, com ~20 s de folga para trocar de janela.

Deck: https://claude.ai/artifact/ArZHWCZMndh1ddtqHjMpWv

## Antes de começar

- Compilar o build de apresentação (Windows: `cmake -G Ninja -B build-release -S . -DCMAKE_BUILD_TYPE=Release && cmake --build build-release`;
  macOS: `make -f Makefile.macOS`).
- Ensaiar uma vez com `bash tests/run_demo.sh` e conferir que cada demo imprime
  `DEMO <nome>: roteiro terminou, estado esperado OK`.
- Na hora: deck em tela cheia, terminal com `bash tests/run_demo.sh` já rodando (a janela da demo 1 abre
  maximizada atrás do deck). **Fechar a janela do jogo abre a próxima demo.** Se algo der errado no meio,
  `bash tests/run_demo.sh 4` recomeça da demo 4.

---

## 1. Capa — 0:20

> Boa tarde. Somos o Gabriel e o Bruno, e o nosso trabalho é o Rail Rush, um corredor infinito sobre
> trilhos feito em OpenGL 3.3, com as matrizes, as câmeras e as colisões implementadas por nós. Vamos
> mostrar o jogo rodando ao vivo enquanto passamos pelos requisitos.

## 2. O jogo — 1:00 · demo 1 `demo_menu`

> O jogo é inspirado no Subway Surfers, e a ideia cabe numa frase: corra pelos trilhos, desvie dos trens
> e junte moedas. O personagem corre
> sozinho e vai acelerando; o jogador troca entre três faixas, pula as barreiras baixas e rola por baixo
> das altas. Os obstáculos são gerados em trechos de 30 metros, com uma garantia: sempre existe pelo
> menos uma faixa livre.

*(Trocar para a janela do jogo.)*

> O jogo abre neste menu, feito com Dear ImGui. Com o mouse dá para escolher o personagem, o guri ou a
> guria, e começar a corrida.

*(Clicar em "Personagem", depois em "Jogar"; jogar ~20 s com as setas, pegando moedas.)*

> A pontuação soma a distância e as moedas. Também temos os power-ups clássicos (ímã, tênis e pontos em
> dobro) e um cofrinho, que vamos mostrar daqui a pouco.

*(Fechar a janela: a demo 2 abre atrás do deck.)*

## 3. Arquitetura — 0:50

> O código é dividido em módulos, cada um cuidando de uma parte do jogo: o track.cpp monta a pista com retas,
> curvas e túneis; o game.cpp tem as regras, o jogador, os obstáculos e a pontuação; o collisions.cpp tem
> todos os testes de intersecção; e há módulos próprios para as câmeras, a curva de Bézier, as partículas e o
> esqueleto do personagem. O main.cpp e os shaders cuidam da janela e do desenho. A cada quadro, as teclas
> entram, o jogo avança com o Δt, a câmera se ajusta e a cena é desenhada a partir desse estado.

> Uma decisão que simplificou muito: o jogo raciocina em coordenadas de pista (lateral, altura e distância
> percorrida), como se a pista fosse reta. Só na hora de desenhar convertemos para o mundo, seguindo as
> curvas. Assim as colisões ficam simples e funcionam igual na reta e na curva.

## 4. Matrizes e câmeras — 1:30 · demos 2 `demo_curve_tunnel` e 3 `demo_free_camera`

> Todas as matrizes são nossas: a view com Matrix_Camera_View, a projeção com Matrix_Perspective e,
> para a sombra, Matrix_Orthographic. Não usamos nenhuma função da GLM nem da GLU que monte matrizes.

*(Trocar para a demo 2; ela roda sozinha por ~16 s.)*

> A primeira câmera é look-at em terceira pessoa: fica 6 metros atrás e 3,5 metros acima, e é suavizada
> exponencialmente com o Δt. Vejam a troca de faixa dentro da curva: o personagem, a câmera, os trilhos e
> os prédios seguem o referencial da pista. Agora, entrando no túnel, a câmera desce para 2,2 metros e
> chega mais perto do jogador, de forma suave, e a cena escurece, porque o sol não entra no túnel. As
> luzes que aparecem são as luminárias do teto, que são luzes pontuais. Na saída tudo volta.

*(A demo pausa sozinha no fim. Fechar a janela; a demo 3 abre já na câmera livre.)*

> A segunda câmera é livre: a tecla C congela o jogo, e a gente voa com WASD, Espaço e Shift, girando o
> olhar com o mouse.

*(Voar até o trem e encostar nele.)*

> A câmera livre também é uma esfera de colisão: ela não atravessa o trem, os prédios nem o chão, e
> desliza ao longo das paredes.

## 5. Iluminação, sombras e texturas — 1:00 · continua a demo 3

*(Subir com Espaço e olhar para baixo.)*

> A iluminação é Blinn-Phong em todos os objetos: ambiente, difusa e especular, com o sol e as oito
> luzes pontuais mais próximas. Usamos Phong, por fragmento, em quase tudo, e Gouraud, por vértice, nas
> moedas, para mostrar os dois modelos. As sombras são por shadow mapping: renderizamos a cena do ponto de
> vista do sol, com uma projeção ortográfica, num mapa de 4096 por 4096, e filtramos com doze amostras.

*(Descer rente ao muro de pedra e à fachada de tijolo.)*

> São doze imagens de textura: brita, dormentes, trilhos, tijolo, pedra, terreno, além das texturas dos
> modelos. As coordenadas de textura são em metros, então nada estica, nem nas curvas.

*(Apertar C, rolar sob a barreira alta com a seta para baixo, fechar a janela.)*

## 6. Colisões em collisions.cpp — 1:10 · demo 4 `demo_ramp_roof`

> Todos os testes de intersecção estão em collisions.cpp, como o enunciado pede, e cada um tem uma
> função no jogo. O principal é caixa contra caixa: a caixa do jogador, varrida ao longo do passo para não
> atravessar nada num quadro lento, contra as partes de cada obstáculo. Se encostar, é fim de jogo. Esfera
> contra caixa coleta moedas e power-ups, e esfera contra esfera é o alcance do ímã.

*(A demo 4 roda sozinha por ~8 s.)*

> Aqui estão as colisões mais interessantes: a rampa calcula a altura sob os pés e o jogador sobe; no
> teto do trem, um teste de pouso faz o teto virar chão; e dá para pular de um teto para o outro. Caindo
> na faixa da esquerda, ele rola sob a barreira alta e pula a baixa.

*(Pausa sozinha; P para continuar e jogar alguns segundos, se der. Fechar a janela.)*

## 7. Bézier e partículas — 1:00 · demo 5 `demo_powerups_pig`

> O requisito da curva de Bézier virou um power-up: o cofrinho. Ao pegá-lo, um porco voador percorre uma
> Bézier cúbica no céu. Os quatro pontos de controle são relativos ao jogador, então o voo acompanha a
> corrida; o parâmetro t avança com o Δt e a derivada da curva orienta o porco.

*(A demo 5 roda ~7 s: ímã, x2, cofrinho.)*

> Enquanto voa, ele solta moedas, que caem com gravidade. E aqui está a nossa funcionalidade extra: o
> sistema de partículas. Cada coleta gera uma explosão de billboards, 30 numa moeda e 80 num power-up, com
> blending aditivo e um pool fixo de 512 partículas. Vejam também o ímã puxando as moedas das faixas
> vizinhas e o HUD com o tempo de cada power-up.

*(Pausa no fim do voo. Fechar a janela.)*

## 8. Animação esquelética e GUI — 1:10 · demo 6 `demo_death`

> O personagem é animado por esqueleto. São 23 juntas numa hierarquia de pai para filho: cada junta tem
> uma translação, rotação e escala locais, e a matriz global é a do pai vezes a local, com essa matemática
> escrita por nós. Os clipes da KayKit (corrida, pulo, desvio e morte) são misturados com slerp, e o
> skinning acontece no vertex shader. O rolamento é uma cambalhota procedural, montada sobre a pose.

*(A demo 6 roda ~5 s: pula e bate no trem.)*

> Batendo no ar, toca a animação de morte e aparece a janela de fim de jogo, que é a segunda parte do
> extra: a interface com menu, pausa, HUD e fim de jogo, toda clicável com o mouse.

*(Apertar Enter: corrida nova, com pista nova. Jogar enquanto fala, se der.)*

## 9. Uso de IA e testes — 1:20

> A ferramenta de IA que usamos foi o Claude Code. Ele ajudou no planejamento, com o plano de implementação
> em fases a partir da especificação; na escrita do código da pista, das colisões, das câmeras, dos shaders,
> das partículas e da animação esquelética; no script que gera os modelos procedurais; na depuração, achando
> bugs de colisão, Z-fighting e build; e na preparação desta apresentação, com as demos e o deck.

> E foi por causa da IA que criamos os testes: eles existem para ela não alucinar nem quebrar código que já
> funcionava. Uma mudança só entrava com tudo passando. Como a lógica fica separada do desenho, são 190 testes
> com assert que rodam sem abrir o jogo, por exemplo garantindo que o gerador sempre deixa uma faixa passável. E
> 49 cenários de ponta a ponta rodam o executável de verdade, com teclas injetadas, screenshots e checagem
> de erros de OpenGL; seis deles são exatamente as demos que vocês acabaram de ver.

## 10. Encerramento — 0:20

> Esse foi o Rail Rush. Obrigado, e ficamos à disposição para perguntas.

---

## Plano B (o jogo não roda na máquina do laboratório)

1. Tentar o notebook da dupla no projetor (o deck e o jogo estão nele).
2. Se nenhum rodar: apresentar só pelo deck. Os slides 2 e 4 a 8 têm uma screenshot real da mesma demo
   (geradas pelos cenários `demo_*`); trocar "vejam aqui" por "nesta imagem" e descrever o que a demo
   mostraria. As screenshots maiores estão em `bin/<plataforma>/e2e/demo_*.png` depois de
   `bash tests/run_e2e.sh demo_menu demo_curve_tunnel demo_free_camera demo_ramp_roof demo_powerups_pig demo_death`.
3. Uma demo travou no meio: fechar a janela (abre a próxima) ou, no terminal, `Ctrl+C` e
   `bash tests/run_demo.sh <número da próxima>`.
