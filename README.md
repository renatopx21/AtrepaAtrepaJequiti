# Atrepa Atrepa

Jogo de tabuleiro em terminal desenvolvido em **C**, utilizando um **TAD de Pilha Dinâmica** para representar e empilhar as peças no tabuleiro.

![Preview do jogo](docs/tabini10x10.png)
![Resultado final do jogo](docs/resfim10x10.png)

## Regras e controles

- **Tabuleiro:** dimensão $N \times N$ escolhida no início (entre `5` e `10`).
- **Jogadores:** de `2` a `4` (`A`, `B`, `C` e `D`, diferenciados por cor).
- **Movimento:**
  1. Informe a **linha** (`1–N`) e a **coluna** (`a–...`) da sua pilha.
  2. Escolha a direção da pilha adjacente usando o teclado numérico (`numpad`):
     ```text
     7  8  9
     4     6
     1  2  3
     ```
- **Regra de empilhamento:** uma pilha só pode ser colocada sobre outra adjacente se tiver altura **maior ou igual** à pilha de destino.
- **Fim de jogo:** jogadores sem movimentos válidos são eliminados; ao restar apenas um jogador ativo, vence quem somar mais peças no tabuleiro (ou ocorre empate).

## Estrutura do projeto

- `main.c` — ponto de entrada do programa (`jogo()`).
- `funcoes.h` / `funcoes.c` — lógica do tabuleiro, turnos, validações e placar final.
- `pilhaDinamica.h` / `pilhaDinamica.c` — TAD de pilha dinâmica encapsulado e funções de exibição colorida no terminal.
- `projeto.cbp` — arquivo de projeto para quem quiser abrir no Code::Blocks.

## Como compilar e executar

### Requisitos
- Compilador **GCC**
- Terminal com suporte a **UTF-8** e **cores ANSI (TrueColor)** — recomendado Linux, macOS, WSL ou Git Bash (o código usa `system("clear")` para limpar a tela).

### Via terminal
```bash
gcc -Wall main.c funcoes.c pilhaDinamica.c -lm -o jogo
./jogo
```

### Via Code::Blocks
Abra o arquivo `projeto.cbp` e execute com **Build and Run** (`F9`).
