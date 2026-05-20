#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// declarações de funções e procedimentos

// procedimento operacional
void telaEspera();
void limpaBuffer();
void limpaTela();

// etapa: Abertura
void abertura();

// etapa: Menu Principal
void menuPrincipal();
void opcaoUsuario(char *ptr_opcao);

// etapa: Jogo
void montagemHud(char hudPalavraSecreta[], int tam_palavra_secreta);
void impressaoHudSecreto(char hudPalavraSecreta[], int tamanhoPalavraSecreta);
int hudTentativas(int erros, int maximoTentativas);
void hudLetrasJogadas(char letrasCapturadas[], int totalLetras);
void hudJogo(char hudPalavraSecreta[], int tamanhoPalavraSecreta, int erros, int maximoTentativas, char letrasCapturadas[], int totalLetras, char *letra);
void desenhaForca(int erros);

int letraJaUsada(char letrasCapturadas[], int totalLetras, char letra);
int verificaLetra(char palavraSecreta[], char hudPalavraSecreta[], int tamanhoPalavraSecreta, char letra);
int verificaVitoria(char hudPalavraSecreta[], int tamanhoPalavraSecreta);
void telaVitoria(char palavraSecreta[]);
void telaDerrota(char palavraSecreta[]);

int main() {

    // declarações

    // palavra secreta
    char palavraSecreta[] = "programacao";
    int tamanhoPalavraSecreta = strlen(palavraSecreta);
    char hud[tamanhoPalavraSecreta + 1];

    // usuario
    char usuarioOpcao;
    char *ptr_opcao = &usuarioOpcao;

    // operacional jogo
    int jogadasMaximas = 6; // número clássico do jogo da forca
    char chutesLetras[26]; // máximo de letras do alfabeto
    int totalLetras = 0;   // total de letras já digitadas
    int erros = 0;

    // Etapa 01: Abertura
    limpaTela();
    abertura();
    telaEspera();

    // Etapa 02: Menu Principal
    do {
        limpaTela();
        menuPrincipal();
        opcaoUsuario(ptr_opcao);
        limpaBuffer();

        switch (usuarioOpcao) {
        case '1': {
            // reinicia o estado do jogo
            montagemHud(hud, tamanhoPalavraSecreta);
            totalLetras = 0;
            erros = 0;
            memset(chutesLetras, 0, sizeof(chutesLetras));

            // loop do jogo
            while (erros < jogadasMaximas && !verificaVitoria(hud, tamanhoPalavraSecreta)) {
                char letra;
                limpaTela();
                hudJogo(hud, tamanhoPalavraSecreta, erros, jogadasMaximas, chutesLetras, totalLetras, &letra);
                limpaBuffer();

                // normaliza para minúsculo
                letra = tolower(letra);

                // valida se é uma letra
                if (letra < 'a' || letra > 'z') {
                    continue;
                }

                // verifica se já foi usada
                if (letraJaUsada(chutesLetras, totalLetras, letra)) {
                    continue;
                }

                // registra a letra usada
                chutesLetras[totalLetras] = letra;
                totalLetras++;

                // verifica se acertou
                int acertou = verificaLetra(palavraSecreta, hud, tamanhoPalavraSecreta, letra);
                if (!acertou) {
                    erros++;
                }
            }

            // resultado final
            limpaTela();
            if (verificaVitoria(hud, tamanhoPalavraSecreta)) {
                telaVitoria(palavraSecreta);
            } else {
                telaDerrota(palavraSecreta);
            }
            telaEspera();
            break;
        }
        case '0':
            limpaTela();
            printf("╔══════════════════════════════════════╗\n");
            printf("║         Até a próxima! Tchau!        ║\n");
            printf("╚══════════════════════════════════════╝\n");
            break;
        default:
            break;
        }

    } while (usuarioOpcao != '0');

    return 0;
}

// ─── Procedimentos operacionais ───────────────────────────────────────────────

void telaEspera() {
    while (getchar() != '\n');
}

void limpaBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void limpaTela() {
    system("clear");
}

// ─── Abertura ────────────────────────────────────────────────────────────────

void abertura() {
    printf("╔══════════════════════════════════════╗\n");
    printf("║                                      ║\n");
    printf("║     █░█ ▄▀█ █▄ █ █▀▀ ▄▀█ █ █ █▀▀     ║\n");
    printf("║     █▀█ █▀█ █░▀█ █▄█ █▀█ █▄█ ██▄     ║\n");
    printf("║          █▀█ █░█ █▀▀ █▀▀ ▀█▀         ║\n");
    printf("║                                      ║\n");
    printf("║    'Adivinhe a palavra. Salve o      ║\n");
    printf("║           enforcado.'                ║\n");
    printf("║                                      ║\n");
    printf("║       Pressione ENTER para           ║\n");
    printf("║            continuar...              ║\n");
    printf("║                                      ║\n");
    printf("╚══════════════════════════════════════╝\n");
}

// ─── Menu Principal ───────────────────────────────────────────────────────────

void menuPrincipal() {
    printf("╔══════════════════════════════════════╗\n");
    printf("║              HANGQUEST               ║\n");
    printf("╠══════════════════════════════════════╣\n");
    printf("║                                      ║\n");
    printf("║     [1]  Jogar                       ║\n");
    printf("║     [0]  Sair                        ║\n");
    printf("║                                      ║\n");
    printf("╚══════════════════════════════════════╝\n");
    printf("   Escolha uma opcao: ");
}

void opcaoUsuario(char *ptr_opcao) {
    *(ptr_opcao) = getchar();
}

// ─── Jogo ─────────────────────────────────────────────────────────────────────

void montagemHud(char hudPalavraSecreta[], int tam_palavra_secreta) {
    for (int i = 0; i < tam_palavra_secreta; i++) {
        hudPalavraSecreta[i] = '_';
    }
    hudPalavraSecreta[tam_palavra_secreta] = '\0';
}

void impressaoHudSecreto(char hudPalavraSecreta[], int tamanhoPalavraSecreta) {
    for (int i = 0; i < tamanhoPalavraSecreta; i++) {
        printf("%c ", hudPalavraSecreta[i]);
    }
}

int hudTentativas(int erros, int maximoTentativas) {
    return maximoTentativas - erros;
}

void hudLetrasJogadas(char letrasCapturadas[], int totalLetras) {
    for (int i = 0; i < totalLetras; i++) {
        printf("%c ", letrasCapturadas[i]);
    }
    if (totalLetras == 0) {
        printf("-");
    }
}

// Desenha a forca progressivamente conforme os erros
void desenhaForca(int erros) {
    // cabeça, corpo, braço esq, braço dir, perna esq, perna dir
    char cabeca  = (erros >= 1) ? 'O' : ' ';
    char corpo   = (erros >= 2) ? '|' : ' ';
    char bracoE  = (erros >= 3) ? '/' : ' ';
    char bracoD  = (erros >= 4) ? '\\' : ' ';
    char pernaE  = (erros >= 5) ? '/' : ' ';
    char pernaD  = (erros >= 6) ? '\\' : ' ';

    printf("║        +---+                         ║\n");
    printf("║        |   |                         ║\n");
    printf("║        |   %c                         ║\n", cabeca);
    printf("║        |  %c%c%c                        ║\n", bracoE, corpo, bracoD);
    printf("║        |  %c %c                        ║\n", pernaE, pernaD);
    printf("║        |                             ║\n");
    printf("║       =========                      ║\n");
}

void hudJogo(char hudPalavraSecreta[], int tamanhoPalavraSecreta, int erros, int maximoTentativas, char letrasCapturadas[], int totalLetras, char *letra) {
    printf("╔══════════════════════════════════════╗\n");
    printf("║              HANGQUEST               ║\n");
    printf("╠══════════════════════════════════════╣\n");
    printf("║                                      ║\n");
    desenhaForca(erros);
    printf("║                                      ║\n");
    printf("╚══════════════════════════════════════╝\n");
    printf("\n");
    printf("   Palavra: ");
    impressaoHudSecreto(hudPalavraSecreta, tamanhoPalavraSecreta);
    putchar('\n');
    printf("\n");
    printf("   Tentativas restantes: %d\n", hudTentativas(erros, maximoTentativas));
    printf("   Letras usadas: ");
    hudLetrasJogadas(letrasCapturadas, totalLetras);
    putchar('\n');
    printf("\n");
    printf("   Digite uma letra: ");
    *(letra) = getchar();
}

// ─── Lógica do jogo ───────────────────────────────────────────────────────────

// Retorna 1 se a letra já foi usada, 0 caso contrário
int letraJaUsada(char letrasCapturadas[], int totalLetras, char letra) {
    for (int i = 0; i < totalLetras; i++) {
        if (letrasCapturadas[i] == letra) {
            return 1;
        }
    }
    return 0;
}

// Verifica se a letra está na palavra secreta e atualiza o HUD.
// Retorna 1 se acertou, 0 se errou.
int verificaLetra(char palavraSecreta[], char hudPalavraSecreta[], int tamanhoPalavraSecreta, char letra) {
    int acertou = 0;
    for (int i = 0; i < tamanhoPalavraSecreta; i++) {
        if (palavraSecreta[i] == letra) {
            hudPalavraSecreta[i] = letra;
            acertou = 1;
        }
    }
    return acertou;
}

// Retorna 1 se não há mais '_' no HUD (vitória), 0 caso contrário
int verificaVitoria(char hudPalavraSecreta[], int tamanhoPalavraSecreta) {
    for (int i = 0; i < tamanhoPalavraSecreta; i++) {
        if (hudPalavraSecreta[i] == '_') {
            return 0;
        }
    }
    return 1;
}

void telaVitoria(char palavraSecreta[]) {
    printf("╔══════════════════════════════════════╗\n");
    printf("║                                      ║\n");
    printf("║         PARABÉNS! VOCÊ VENCEU!       ║\n");
    printf("║                                      ║\n");
    printf("║   A palavra era: %-20s║\n", palavraSecreta);
    printf("║                                      ║\n");
    printf("║       Pressione ENTER para           ║\n");
    printf("║            continuar...              ║\n");
    printf("║                                      ║\n");
    printf("╚══════════════════════════════════════╝\n");
}

void telaDerrota(char palavraSecreta[]) {
    printf("╔══════════════════════════════════════╗\n");
    printf("║                                      ║\n");
    printf("║      QUE PENA! VOCÊ PERDEU...        ║\n");
    printf("║                                      ║\n");
    printf("║   A palavra era: %-20s║\n", palavraSecreta);
    printf("║                                      ║\n");
    printf("║       Pressione ENTER para           ║\n");
    printf("║            continuar...              ║\n");
    printf("║                                      ║\n");
    printf("╚══════════════════════════════════════╝\n");
}