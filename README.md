# 🪓 HangQuest

> Jogo da Forca clássico rodando no terminal, desenvolvido em linguagem C.
> Adivinhe a palavra antes que o enforcado complete sua sentença!

---

## 📋 Índice

- [Sobre](#-sobre)
- [Demonstração](#-demonstração)
- [Funcionalidades](#-funcionalidades)
- [Pré-requisitos](#-pré-requisitos)
- [Instalação](#-instalação)
- [Como usar](#-como-usar)
- [Tecnologias](#-tecnologias)

---

## 📖 Sobre

O **HangQuest** é um jogo da forca desenvolvido em C para rodar diretamente no terminal. O projeto foi criado com o objetivo de praticar e consolidar conhecimentos na linguagem C, explorando conceitos como controle de fluxo, manipulação de strings, arrays e interação com o usuário via terminal.

O jogador deve adivinhar uma palavra secreta letra por letra antes de esgotar suas tentativas. A cada erro, uma parte do boneco é desenhada na forca em ASCII. Adivinhe a palavra e complete sua quest!

---

## 🎬 Demonstração

```
$ ./hangquest

╔══════════════════════════════════════╗
║              HANGQUEST               ║
╠══════════════════════════════════════╣
║                                      ║
║        +---+                         ║
║        |   |                         ║
║        O   |                         ║
║       /|\  |                         ║
║            |                         ║
║       =========                      ║
║                                      ║
╠══════════════════════════════════════╣
║                                      ║
║   Palavra: _ _ L F _ _ H _           ║
║                                      ║
║   Tentativas restantes: 2            ║
║   Letras usadas: Z, X, W, Q          ║
║                                      ║
║   Digite uma letra: _                ║
║                                      ║
╚══════════════════════════════════════╝
```

> 💡 *GIF de demonstração será adicionado em breve.*

---

## ✅ Funcionalidades

- [x]  Tela de abertura com arte ASCII
- [x]  Menu principal interativo com bordas duplas
- [x]  Sorteio aleatório de palavras
- [x]  Desenho progressivo da forca em ASCII (6 estágios)
- [x]  Controle de tentativas restantes
- [x]  Exibição das letras já utilizadas
- [x]  Tela de vitória e derrota
- [x]  Opção de jogar novamente
---

## 🔧 Pré-requisitos

Antes de começar, você vai precisar ter instalado:

- [GCC](https://gcc.gnu.org/) — compilador C (versão 11 ou superior recomendada)
- Sistema operacional: Linux / macOS / Windows (WSL)

Para verificar se o GCC está instalado:

```bash
gcc --version
```

---

## 🚀 Instalação

```bash
# Clone o repositório
git clone https://github.com/seu-usuario/hangquest.git

# Entre na pasta do projeto
cd hangquest

# Compile o projeto
gcc -o hangquest main.c hangquest.c palavras.c ascii.c
```

---

## 💻 Como usar

```bash
# Execute o jogo
./hangquest
```

Após iniciar o jogo:

1. Pressione **ENTER** na tela de abertura
2. Escolha **[1] Jogar** no menu principal
3. Digite uma letra por vez para tentar adivinhar a palavra
4. Você tem **6 tentativas** antes de ser enforcado
5. Ao final, escolha jogar novamente ou sair

---

## 🛠️ Tecnologias

| Tecnologia | Uso |
| --- | --- |
| C (C11) | Linguagem principal |
| GCC | Compilação |

---

<p align="center">
  Se este projeto te ajudou, deixa uma ⭐ no repositório!
</p>
