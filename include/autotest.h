#ifndef _AUTOTEST_H
#define _AUTOTEST_H

// Harness de testes ponta a ponta (E2E): o executável real roda um cenário
// scriptado com dt fixo, teclas injetadas, screenshots e checagem de erros de
// GL. Uso: "main --autotest <cenario>" (a partir de bin/<plataforma>/) ou
// "main --autotest-list". Veja o topo de src/autotest.cpp para criar cenários.
//
// Modo de demonstração ao vivo (apresentação final): "main --demo <cenario>"
// roda o MESMO roteiro (setup, frame_hook, teclas, cliques) em tempo real (dt
// do relógio, com vsync), sem screenshots e sem fechar a janela: no fim do
// roteiro o jogo fica como o cenário deixou (end_pause = pausado) e o teclado
// e o mouse voltam para quem apresenta. Fora do roteiro o jogo se comporta
// como o normal (cursor capturado na câmera livre, pausa ao perder o foco,
// semente nova em "Jogar de novo"). "main --demo-list" lista os cenários demo_*.

#include <string>
#include <vector>

#include <GLFW/glfw3.h>

// Uma ação do script: no instante simulado 'time' (s) injeta a tecla 'key' com
// 'action' (GLFW_PRESS / GLFW_RELEASE) e/ou, se 'screenshot' != NULL, salva o
// quadro atual em e2e/<cenario>_<screenshot>.png. Use key = 0 para só tirar foto.
// Opcionalmente (campos finais, zero quando omitidos) injeta um deslocamento do
// mouse de (mouse_dx, mouse_dy) pixels, como o callback do cursor faria (só tem
// efeito na câmera livre), e/ou clica com o botão esquerdo no botão da GUI
// (ImGui) cujo rótulo é 'click' (ex.: "Jogar"). O clique entra na fila de
// eventos do ImGui como um clique real: aperta no quadro seguinte e solta no
// outro, então a ação do botão acontece 2 quadros depois. Se o botão não
// estiver na tela, o cenário falha.
struct AutotestStep
{
    float       time;
    int         key;
    int         action;
    const char* screenshot;
    float       mouse_dx;
    float       mouse_dy;
    const char* click;
};

struct AutotestScenario
{
    const char*                name;
    float                      duration;    // tempo simulado total (s)
    std::vector<AutotestStep>  steps;       // em ordem crescente de 'time'
    bool (*final_check)(std::string* why) = NULL;  // NULL = só "não crashou, sem erro de GL"
    // Opcional: configura o jogo antes do 1º quadro (ex.: desligar o spawn de
    // obstáculos). Chamado por Autotest_Start().
    void (*setup)() = NULL;
    // Opcional: chamado a cada quadro (antes das teclas do quadro), para
    // registrar estados intermediários que o final_check confere no fim.
    void (*frame_hook)() = NULL;
    // Opcional: o jogo começa no MENU, como fora do autotest (por padrão os
    // cenários pulam o menu e já começam em PLAYING).
    bool start_in_menu = false;
    // Opcional: no fim do roteiro, se o jogo está em PLAYING, pausa (P/ESC ou
    // "Continuar" retomam). Vale nos dois modos (o final_check do autotest vê
    // o jogo já pausado). Usado pelos cenários demo_*.
    bool end_pause = false;
};

// Procura "--autotest <nome>" em argv. Retorna true se o cenário existe.
// Sem a opção, retorna false (modo normal). Com nome desconhecido imprime
// "E2E <nome> FAIL: ..." e encerra o processo com código 1; "--autotest-list"
// imprime os nomes dos cenários e encerra com 0. Chamar antes de glfwInit().
// Também reconhece "--demo <nome>" e "--demo-list" (veja acima); devolve true
// nos dois modos (há um roteiro a rodar).
bool  Autotest_Begin(int argc, char* argv[]);
bool  Autotest_Active();    // só --autotest (no --demo o jogo age como o normal)
bool  Autotest_DemoMode();  // --demo: tempo real, sem screenshots, janela fica aberta
bool  Autotest_ScriptRunning(); // há roteiro (autotest ou demo) ainda não terminado
float Autotest_FixedDt();   // 1/60 s: no autotest o dt é fixo (execução determinística)

// Chamar uma vez, depois de criar/configurar o jogo e antes do 1º quadro:
// roda o 'setup' do cenário (se houver) e, com start_in_menu, põe o jogo no MENU.
void  Autotest_Start();

// Chamar uma vez por quadro, DEPOIS de desenhar e ANTES de glfwSwapBuffers().
// No --demo: sem screenshots; erro de GL só gera aviso; no fim do roteiro
// imprime "DEMO <nome>: ..." (com o resultado do final_check, para ensaio) e
// NÃO fecha a janela.
// 'sim_time' é o tempo simulado acumulado (soma dos dt). Injeta as teclas
// vencidas, tira screenshots, checa glGetError e, ao fim do cenário, imprime
// "E2E <nome> OK" / "E2E <nome> FAIL: <motivo>" e pede o fechamento da janela.
// Falha também se, no fim, sobrar algum passo não executado (tempo > duração).
void  Autotest_AfterFrame(GLFWwindow* window, float sim_time);

// Código de saída do processo (0 = OK, 1 = falha). Retornar de main().
// Se a janela fechou antes do fim do cenário, imprime
// "E2E <nome> FAIL: janela fechada antes do fim" e devolve 1.
int   Autotest_ExitCode();

#endif // _AUTOTEST_H
