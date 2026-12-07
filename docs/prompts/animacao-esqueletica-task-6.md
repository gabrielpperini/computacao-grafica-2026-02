### Task 6: Documentação e verificação final

**Files:**
- Modify: `CLAUDE.md` (seção "GUI" e tabela "Controles" com o botão de personagem; requisitos "Malhas complexas", "Transformações", "Texturas" (a textura nova volta a somar 12 imagens); mapa de módulos; contrato C++ ↔ GLSL com as locations 3/4, `skinned`, `bone_matrices`, `MAX_BONES`; seção "Assets"; "Limitações" (braços/pernas fora da caixa de colisão)), `docs/PLANO-IMPLEMENTACAO.md` (tarefa nova), `PROMPTS.md`, `data/FONTES.txt` (tira `procedural/player.obj`)

- [ ] **Step 1:** Atualizar os documentos. `CLAUDE.md` deve deixar claro que a animação agora é esquelética, com as matrizes calculadas por código próprio, e que os personagens são assets CC0 da KayKit (não mais malha autoral), escolhidos no menu. A dupla precisa citar o botão no manual do `README.md` (a IA não escreve o README).
- [ ] **Step 2:** Rodar o E2E completo no Windows (MinGW, Debug e Release). Expected: todos `OK`, sem warnings.
- [ ] **Step 3: Commit** `IA: documenta a animação esquelética do personagem` e abrir o PR do branch `animacao-esqueletica` para a `main`.

---

## Decisões do coordenador (vinculantes)

- NÃO fazer push e NÃO abrir PR (o controlador pergunta à dupla). O trecho do PR do brief fica de fora.
- Não há Windows nesta máquina: rodar a suíte completa no macOS (`make -f Makefile.macOS`, depois
  `E2E_BIN_DIR=bin/macOS bash tests/run_e2e.sh`) e o `logic_tests`; o `CLAUDE.md` diz que este branch foi
  verificado só no macOS e que Windows/Linux precisam ser conferidos de novo pela dupla.
- Fatos a documentar (conferidos no código): personagens Protagonist_B ("guri", padrão, índice 0) e
  Protagonist_A ("guria", índice 1), KayKit Mystery Monthly Series 5 (CC0), em `data/kaykit/protagonists/`;
  desenhados com `PLAYER_DRAW_HEIGHT` = 1.26 m (a caixa `PLAYER_HEIGHT` continua 1.8); caixa
  `PLAYER_HALF_WIDTH` 0.42 / `PLAYER_HALF_DEPTH` 0.45 (era 0.40 / 0.27: a morte de frente acontece mais cedo);
  centro do desenho por personagem (`PlayerDrawCenterZ`); animação esquelética pelos clipes da KayKit tocados em
  tempo de execução (cgltf, MIT, `third_party/cgltf`), translação da raiz descartada; rolamento procedural
  (encolhe + giro de 360°); contrato C++ ↔ GLSL: atributos 3 (`uvec4 bone_ids`, `glVertexAttribIPointer`) e 4
  (`vec4 bone_weights`), uniforms `skinned` e `bone_matrices[MAX_BONES]`, `MAX_BONES` = 32 injetado por
  `LoadShader`; o skinning vale também no passe de sombra e a pose é calculada uma vez por quadro; menu: botão
  "Personagem: Guri/Guria" + janela à esquerda + câmera vitrine à frente do jogador (corre no lugar).
- Limitações a acrescentar: braços e pernas balançando fora da caixa; coque da guria ~0.245 m atrás da caixa; bola
  do rolamento da guria com 0.587 m (encosta ~2 cm na viga de 1.1 m só visualmente); pose do game over ~3.6 ms por
  quadro no build `-g`; janelas muito estreitas e altas podem sobrepor o painel do menu e o personagem da vitrine.
- Remover do `CLAUDE.md` todas as menções obsoletas (partes rígidas / Kenney Blocky / `player.obj`, tabelas
  `data/kaykit/*.txt`, `extract_run_cycle.py`, `RunCycle`): tabela de requisitos ("Malhas complexas",
  "Transformações geométricas controladas pelo usuário" — agora hierarquia do esqueleto com matrizes nossas —,
  "Texturas": 12 imagens), mapa de módulos, "Assets", tabela "Controles", lista de cenários E2E
  (`character_select`) e "Limitações conhecidas". NÃO editar `README.md` nem `SPEC.md`; o `CLAUDE.md` avisa que a
  dupla precisa citar o botão de personagem no manual do `README.md`.
- `docs/PLANO-IMPLEMENTACAO.md`: entrada curta nova (Tarefa 7.4), marcada.
