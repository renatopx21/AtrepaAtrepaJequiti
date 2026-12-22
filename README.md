# Atrepa Atrepa

Jogo de tabuleiro em terminal desenvolvido em **C**, utilizando um **TAD de Pilha Dinâmica** para representar e empilhar as peças no tabuleiro.

## Exemplo de partida

**Tabuleiro inicial (7×7, 4 jogadores):**

![Tabuleiro inicial 7x7](docs/tabini7x7.png)

**Sequência de jogadas (a partir da vez de A — formato `linha coluna direção`):**

```text
1 d 2 7 e 6 2 f 8 5 a 8 2 d 7 7 f 9 1 f 4 4 a 6 1 c 4 6 g 4 1 e 2 4 b 6 1 b 3 6 f 9 2 e 1 4 c 2 2 c 2 5 g 4 3 d 3 5 c 4 3 c 4 5 f 4 4 e 8 5 b 2 3 b 8 5 e 4 3 e 3 6 b 6 2 b 1 5 d 2 4 f 6 6 c 2 3 a 8 6 d 2 4 g 8 7 c 4 7 d 9 3 g 4 7 b 7 3 f 9
```

**Resultado final após a sequência:**

![Resultado final do jogo](docs/resfim7x7.png)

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
