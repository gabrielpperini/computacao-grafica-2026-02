### Task 5: Escolha entre o guri e a guria no menu

**Files:**
- Modify: `src/main.cpp` (`Gui_Menu`/tela do MENU, função de troca), `src/autotest.cpp` (cenário novo)

**Interfaces:**
- Consumes: `g_Characters`, `g_PlayerCharacter` (Tarefa 4); `GuiButton()`, `StartRunFromMenu()`, `RestartRun()`
- Produces:
  - `void SelectPlayerCharacter(int index);`: põe `g_PlayerCharacter` (0 ou 1; outro valor é ignorado) e zera o estado de animação (`g_JumpAnim`, `g_LaneAnim`, `g_RunPhase`, `g_DeathTime`).
  - No MENU, entre "Jogar" e "Controles", o botão com rótulo `"Personagem: Guri"` ou `"Personagem: Guria"` (o rótulo é o personagem atual), que chama `SelectPlayerCharacter(1 - g_PlayerCharacter)`. Precisa caber na janela de 480x270 do `gui_small_window`.
  - Na tela do MENU, o personagem escolhido aparece correndo ao fundo, como a cena de hoje (o jogador já é desenhado atrás do menu).

- [ ] **Step 1: Escrever o cenário E2E `character_select` em `BuildScenarios()`** (com `start_in_menu`): foto do menu; clica `"Personagem: Guri"` → confere no `final_check`/`frame_hook` que `g_PlayerCharacter == 1` e fotografa; clica `"Jogar"`, corre 2 s sem spawn e fotografa; volta ao menu com P → "Menu", clica `"Personagem: Guria"` (volta ao guri) e "Jogar"; confere `g_PlayerCharacter == 0` e que não houve erro de GL.
- [ ] **Step 2: Rodar e ver falhar.** Run: `cd bin/<plataforma> && ./main --autotest character_select`. Expected: FAIL (botão "Personagem: Guri" não encontrado).
- [ ] **Step 3: Implementar** `SelectPlayerCharacter` e o botão.
- [ ] **Step 4: Rodar e ver passar**, abrir as fotos com Read (o personagem muda na cena) e rodar de novo `gui_small_window`, `menu_pause` e `gui_buttons`. Expected: todos `OK`.
- [ ] **Step 5: Commit** `IA: escolha entre o guri e a guria no menu`.

---



## Decisões do coordenador

- `SelectPlayerCharacter` zera `g_JumpAnim`, `g_LaneAnim`, `g_RunPhase`, `g_DeathTime`; as matrizes de pele (`g_PlayerSkin`) são refeitas inteiras por `ComputePlayerFrame()` a cada quadro antes de qualquer desenho, então não ficam velhas após a troca (as juntas diferem entre os dois esqueletos).
- O botão usa `GuiButton()` (o E2E clica pelo rótulo) e o menu tem de continuar cabendo em `gui_small_window` (480x270).
- E2E: `make -f Makefile.macOS`, depois `E2E_BIN_DIR=bin/macOS bash tests/run_e2e.sh character_select` e os cenários citados no brief.

## Fix round 1 (decisão do controlador, vinculante)

O personagem escolhido tem de aparecer ao fundo do MENU (a janela centralizada o escondia por completo):
1. Só no MENU principal, a janela fica à esquerda (mesmas regras de escala; cabe e clica em gui_small_window).
2. Só no MENU, câmera "vitrine" à frente do jogador, na altura do peito, um pouco de lado, olhando de volta, com o personagem no terço direito da tela, inteiro. Matrix_Camera_View/Matrix_Perspective, calculada a partir de FrameAt(s). Não mexer na câmera de 3ª pessoa nem em outros modos; sair do menu (Jogar) volta à câmera normal sem glitch (g_Camera.Snap já é usado).
3. No MENU o personagem corre no lugar: só g_RunPhase avança com dt; a lógica do jogo segue parada; o passe de sombra continua funcionando.
4. E2E: sujar o estado de animação no frame_hook antes de uma troca e conferir que SelectPlayerCharacter zerou; foto do menu de cada personagem, olhando as duas: o personagem aparece à direita da janela, sem sobrepor.
5. Rodar character_select, gui_small_window, menu_pause, gui_buttons, gui_keys, game_over_menu, smoke, shadows.
