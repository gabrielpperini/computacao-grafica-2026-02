#!/usr/bin/env bash
# Demonstração ao vivo da apresentação final: roda os cenários demo_* (main --demo
# <cenario>) NA ORDEM DO DECK. Cada um leva o jogo, em tempo real, até o ponto do
# slide e devolve o teclado e o mouse para quem apresenta (a janela não fecha).
# FECHAR A JANELA (botão de fechar da janela, ou "Sair" no menu) abre a próxima demo.
#
# Uso (na raiz do repositório, depois de compilar):
#   bash tests/run_demo.sh            # todas, na ordem do deck
#   bash tests/run_demo.sh 4          # da 4ª em diante (retomar depois de um imprevisto)
#   bash tests/run_demo.sh demo_death # só as demos com esses nomes
#   bash tests/run_demo.sh --list     # lista numerada
# Executável: no Windows bin/Release (o build da apresentação; cai para bin/Debug
# com aviso), no macOS bin/macOS, no Linux bin/Linux. DEMO_BIN_DIR=... troca a pasta.

set -u

cd "$(dirname "$0")/.." || exit 1

case "$(uname -s)" in
    MINGW*|MSYS*|CYGWIN*)
        EXE="./main.exe"
        BIN_DIR="${DEMO_BIN_DIR:-bin/Release}"
        if [ -z "${DEMO_BIN_DIR:-}" ] && [ ! -x "$BIN_DIR/$EXE" ] && [ -x "bin/Debug/$EXE" ]; then
            echo "DEMO: aviso: bin/Release nao encontrado, usando bin/Debug (mais lento)." >&2
            BIN_DIR="bin/Debug"
        fi ;;
    Darwin*) EXE="./main"; BIN_DIR="${DEMO_BIN_DIR:-bin/macOS}" ;;
    *)       EXE="./main"; BIN_DIR="${DEMO_BIN_DIR:-bin/Linux}" ;;
esac

if [ ! -x "$BIN_DIR/$EXE" ]; then
    echo "DEMO: executavel $BIN_DIR/$EXE nao encontrado (compile antes; veja COMPILACAO.md)." >&2
    exit 1
fi
cd "$BIN_DIR" || exit 1

DEMOS="$($EXE --demo-list | tr -d '\r')"
[ -n "$DEMOS" ] || { echo "DEMO: nenhum cenario demo_* listado" >&2; exit 1; }

if [ "$#" -gt 0 ] && [ "$1" = "--list" ]; then
    printf '%s\n' "$DEMOS" | nl -w2 -s'. '
    exit 0
fi

if [ "$#" -eq 0 ]; then
    SELECTED="$DEMOS"
elif [ "$#" -eq 1 ] && printf '%s' "$1" | grep -Eq '^[0-9]+$'; then
    SELECTED="$(printf '%s\n' "$DEMOS" | tail -n +"$1")"
else
    SELECTED="$*"
fi

total="$(printf '%s\n' $SELECTED | wc -l | tr -d ' ')"
i=0
for name in $SELECTED; do
    i=$((i + 1))
    echo "=== demo $i/$total: $name  (feche a janela para ir para a proxima)"
    $EXE --demo "$name" 2>&1 | tr -d '\r' | grep -E '^DEMO|ERROR'
done
echo "=== fim das demos"
