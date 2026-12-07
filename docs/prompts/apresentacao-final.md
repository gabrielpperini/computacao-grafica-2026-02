# Apresentação final: deck, cenários de demo ao vivo e roteiros (2026-12-07)

Ferramenta: Claude Code (Claude Opus 5.5), sessão única (sem subagentes).

## Prompt 1 (texto exato)

```
Preciso preparar a apresentação final do Rail Rush (07 e 09/12, máx. 10 min,
para a turma e o professor). A demo é AO VIVO, rodando o jogo durante a fala.
Faz em 4 partes:

1. LEVANTAMENTO
   Lê o ordem-trabalho.md (critérios de avaliação da apresentação e requisitos
   técnicos) e o checklist do CLAUDE.md. Monta uma lista do que PRECISA aparecer
   (todo requisito obrigatório + funcionalidade extra + o que o SPEC.md prometeu)
   e do que é bom mostrar (sombras, animações KayKit, porco em Bézier, túnel,
   rampas/teto do trem). Pra cada item: onde está no código e como mostrar
   visualmente em poucos segundos. Me mostra essa lista antes de seguir.

2. DECK (artifact de slides)
   ~8–10 slides pra 10 min: título/dupla, o jogo em 1 frase, arquitetura
   (módulos sem GL + testes), um slide por grupo de requisitos (matrizes/câmeras,
   iluminação/sombras/texturas, colisões em collisions.cpp, Bézier, animação
   hierárquica, extras: partículas e GUI), testes (logic_tests + E2E),
   uso de IA (só fatos do histórico; a análise crítica é nossa),
   encerramento. Usa screenshots reais do jogo (gera com os cenários E2E
   existentes, ex. showcase/shadows/piggy/tunnel, e lê as imagens antes de usar).
   Em cada slide, marca qual cenário de demo roda naquele momento.
   Não escreve nada no README.md nem no SPEC.md.

3. CENÁRIOS DE DEMO AO VIVO
   Cria cenários em BuildScenarios() (src/autotest.cpp), um por bloco do deck
   (ex. demo_curve_tunnel, demo_ramp_roof, demo_powerups_pig, demo_free_camera,
   demo_death), que deixam o jogo no ponto certo pra mostrar a feature.
   Pra rodar ao vivo eles precisam:
   - rodar em TEMPO REAL (dt do relógio, não fixo), sem screenshots;
   - deixar a janela aberta no fim e devolver o controle do teclado/mouse pra
     quem está apresentando (ex. depois do roteiro, o jogo segue jogável ou
     fica pausado esperando);
   - ser rápidos de trocar (um comando ou tecla por cenário).
   O harness atual fecha a janela no fim e usa dt fixo, então propõe a menor
   mudança (ex. flag --demo <cenario> reaproveitando setup/frame_hook) ANTES de
   implementar. Os cenários --autotest existentes continuam passando.
   Inclui um script (tests/run_demo.sh ou similar) que roda a sequência na
   ordem do deck usando o build Release, e um cenário de E2E normal que
   confere que cada cenário de demo chega ao estado esperado sem erro de GL.
   Roda o run_e2e.sh e o logic_tests e confere screenshots antes de dizer
   que está pronto.

4. ROTEIRO DE FALA, EM DUAS VERSÕES (pra gente comparar)
   a) Versão completa: texto corrido por slide, com tempo de cada um e
      divisão entre os dois integrantes.
   b) Versão esqueleto: por slide, só tópicos curtos (o que precisa ser dito,
      qual dado/número citar, qual demo rodar) e tempo, pra gente escrever
      a fala com nossas palavras.
   Salva as duas em docs/apresentacao/ (roteiro-completo.md e
   roteiro-topicos.md), fora do README.

Regras do repo: commits de código com prefixo "IA: ", este prompt registrado
em PROMPTS.md / docs/prompts/, cenários e flag de demo documentados no
CLAUDE.md, nada de helpers de matriz proibidos.

Entrega final: link do deck, comandos de demo na ordem da apresentação,
as duas versões do roteiro e um plano B (screenshots no deck) caso a
máquina do laboratório não rode o jogo.
```

## Proposta da IA aprovada antes de implementar (resumo)

- Flag `main --demo <cenario>` (e `--demo-list`) reaproveitando `setup`, `frame_hook` e os passos de
  `BuildScenarios()`: dt do relógio, sem screenshots, sem fechar a janela; campo `end_pause` (pausa no fim do
  roteiro); fora do roteiro o jogo age como o normal.
- `tests/run_demo.sh`: roda os `demo_*` na ordem do deck; fechar a janela abre a próxima; `run_demo.sh N`
  recomeça da N-ésima.
- Cenários `demo_menu`, `demo_curve_tunnel`, `demo_free_camera`, `demo_ramp_roof`, `demo_powerups_pig`,
  `demo_death`. A conferência E2E é cada `demo_*` rodando no `--autotest` (com `final_check` e fotos), em vez
  de um cenário único.

## Prompt 2 (texto exato)

```
reavalia tudo com os novos commits que entraram na main

depois pode seguir
1. está ok
2. sim serve
3. nao precisa dividir a gente faz na hora
```

(Com isso a versão completa do roteiro não divide a fala entre os integrantes.)

## Ajuste do slide de uso de IA (2026-12-07)

> na parte de uso de IA coloca só a IA que foi usada que foi o claude code, nao coloca quantidades nem nada, só fala no que ela ajudou

Slide 10 do deck e seção 10 dos dois roteiros: só a ferramenta (Claude Code) e onde ajudou; sem números de commits nem espaço para análise crítica.

## Testes junto com IA (2026-12-07)

> quero que tu coloque a parte de testes junto com IA pq os testes foram criados pra ia nao entrar em alucinacao ou quebrar outro codigo

O slide de testes saiu do deck e virou a coluna "Por que os testes" do slide de IA (10 slides no total); nos roteiros, as seções 9 e 10 viraram "9. Uso de IA e testes" (1:20).

## Slide de arquitetura (2026-12-07)

> nao foca nisso de usar ou nao open GL, só explica a arquitetura em geral

Slide 3 e seção 3 dos roteiros: módulos e o que cada um faz, o fluxo de um quadro e as coordenadas de pista; sem a coluna "Usa GL?" nem a ênfase em "não depender de OpenGL".

## Inspiração no slide 2 (2026-12-07)

> no segundo slide fala que é baseado no subway surfers

Slide 2 (o 1º item virou "Inspirado no Subway Surfers") e seção 2 dos dois roteiros.
