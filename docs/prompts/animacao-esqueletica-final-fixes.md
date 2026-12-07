# Ajustes finais da revisão — animação esquelética (brief)

Branch `animacao-esqueletica`. Quatro mudanças pequenas:

1. `src/main.cpp`: VAOs sem esqueleto deixam o atributo 3 (`uvec4 bone_ids`, lido só com uniform `skinned != 0`)
   desligado; o valor genérico é float por padrão (indefinido para entrada inteira em drivers rígidos). Na
   inicialização, depois de criar o programa, `glVertexAttribI4ui(3, 0, 0, 0, 0);` com comentário em português
   (conferir a recarga com `R` e que o GLAD expõe a função).
2. `src/main.cpp`, junto de `const int MAX_BONES = 32;`: comentário de que o vertex shader usa ~180 slots vec4
   (128 dos ossos), o mínimo do GL 3.3 é 256 vec4 (1024 componentes), e MAX_BONES não deve subir a 64 sem
   conferir `GL_MAX_VERTEX_UNIFORM_COMPONENTS`.
3. `src/player_pose.cpp`, nas funções de vértice mais baixo / ajuste do lift: comentário de que isso só assenta o
   DESENHO no chão (visual), não é teste de interseção de jogo (esses ficam em `src/collisions.cpp`).
4. `CLAUDE.md`, parágrafo do pipeline: trocar `torso` (não existe mais) por um nome existente.

Verificação: `make -f Makefile.macOS` sem warnings; E2E `smoke`, `character_select`, `shadows`; `logic_tests` OK.
