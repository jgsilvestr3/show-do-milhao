# 💰 Show do Milhão

Jogo de perguntas e respostas para o terminal, inspirado no programa *Show do Milhão*. Trabalho da disciplina de **Programação 2**, escrito em C/C++ (`show_milhao.cpp`).

## 👥 Autores

- Bruno
- Pedro Affonso
- João Gabriel

## 🎮 Como funciona

O jogador responde perguntas de múltipla escolha (alternativas **a, b, c, d**) de dificuldade crescente. A cada acerto, o prêmio acumulado aumenta. Se errar, o jogo termina e o programa mostra a resposta correta.

| Nível | Perguntas na partida | Prêmio por acerto |
|-------|----------------------|-------------------|
| Fácil | 5 | R$ 1.000 |
| Médio | 5 | R$ 10.000 |
| Difícil | 5 | R$ 100.000 |
| Super difícil | 1 (pergunta final) | **R$ 1.000.000** |

As perguntas de cada nível são sorteadas aleatoriamente e nunca se repetem na mesma partida.

### 🆘 Ajudas

Em qualquer pergunta, em vez de uma alternativa, digite o número da ajuda:

| Tecla | Ajuda | O que faz | Usos |
|-------|-------|-----------|------|
| `1` | Pular pergunta | Sorteia outra pergunta do mesmo nível | 3x |
| `2` | Plateia | Mostra 30 votos simulados, 40% deles na resposta correta | 3x |
| `3` | Universitários | Mostram 3 opiniões: duas na resposta certa e uma errada | 3x |
| `4` | Cartas | Sorteia uma carta (0 a 3) que revela algumas alternativas, sempre incluindo a correta | 3x |
| `5` | Parar | Encerra o jogo | - |

## 🛠️ Tecnologias

- Linguagem C/C++ (usa apenas `stdio.h`, `stdlib.h` e `time.h`)
- Compilador `g++` (ou `gcc`)
- Perguntas em arquivo binário (`perguntas.dat`)

## 📁 Estrutura do repositório

```
Show-do-Milhao/
├── show_milhao.cpp   # Código-fonte do jogo
├── perguntas.dat     # Banco com 70 perguntas (arquivo binário)
├── output/
│   └── show_milhao.exe   # Executável já compilado (Windows)
└── README.md
```

## 🚀 Como executar

### Opção 1: executável pronto (Windows)

Abra o terminal na pasta `output` e execute:

```bash
cd output
show_milhao.exe
```

### Opção 2: compilando o código

```bash
# 1. Clone o repositório
git clone https://github.com/jgsilvestr3/Show-do-Milhao.git
cd Show-do-Milhao

# 2. Compile, gerando o executável dentro da pasta output
g++ show_milhao.cpp -o output/show_milhao

# 3. Execute a partir da pasta output
cd output
./show_milhao          # Linux / macOS
show_milhao.exe        # Windows
```

> ⚠️ **Importante:** o programa abre o arquivo `../perguntas.dat`, ou seja, ele precisa ser executado de **dentro da pasta `output`**, com o `perguntas.dat` na pasta acima. Se aparecer `Erro ao abrir arquivo`, é porque o programa foi executado de outro lugar.

## 🗂️ Formato do arquivo `perguntas.dat`

O arquivo é binário e contém exatamente **70 registros** (a struct `pergunta`), de **322 bytes** cada:

| Campo | Tipo | Descrição |
|-------|------|-----------|
| `nivel` | `char` | Nível da pergunta (1, 2, 3 ou 4) |
| `descricao` | `char[200]` | Enunciado |
| `alt` | `char[4][30]` | As 4 alternativas |
| `alt_correta` | `char` | Letra correta (`a`, `b`, `c` ou `d`) |

A posição no arquivo define o nível usado no sorteio:

| Posições | Nível | Quantidade |
|----------|-------|------------|
| 0 a 19 | Fácil | 20 |
| 20 a 39 | Médio | 20 |
| 40 a 59 | Difícil | 20 |
| 60 a 69 | Super difícil | 10 |

Para adicionar perguntas, mantenha essa estrutura e a ordem por nível. O programa lê sempre 70 registros.

## ⚠️ Limitações conhecidas

- Não há verificação de que o arquivo realmente tem 70 perguntas.
- Ao escolher **Parar**, o jogo encerra sem exibir o valor acumulado.
- Enunciados e alternativas não usam acentos (limite de codificação do terminal).

---

*Projeto acadêmico, sem fins lucrativos. "Show do Milhão" é uma marca do SBT e este projeto não possui vínculo oficial com ela.*
