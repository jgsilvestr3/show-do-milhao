// Alunos: Bruno, Pedro Affonso (outra turma), João Gabriel.
// falta implementar os recursos


#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct{
    char nivel; // 1, 2, 3 ou 4
    char descricao[200]; // enunciado
    char alt[4][30]; // alternativas
    char alt_correta; // a, b, c ou d
 }pergunta;

int sorteio_perguntas(int nivel, int usados[], int *usadosCount);
void mostra_pergunta(pergunta p, int nr, float valor);

int main() {
    float valor = 0; //valor que o participante está ganhando
    pergunta perguntas[70]; //vetor do struct para receber as perguntas do arquivo
    int nr_questao = 1; // mostra em qual alternativa o participante já está
    char resposta;
    // arrays e contadores para marcar perguntas já usadas em cada nível
    int usadosFacil[20], usadosMedio[20], usadosDificil[20], usadosSuper[10];
    int countFacil = 0, countMedio = 0, countDificil = 0, countSuper = 0;
    int idx;
    //size_t lidas; --> lidas é a variável pra conferir se o arquivo tem as 70 questões
    srand(time(NULL));  

    FILE *arquivo = fopen("../perguntas.dat", "rb");
    if (arquivo == NULL) {
        perror("Erro ao abrir arquivo");
        return 1;
    }

    fread(perguntas, sizeof(pergunta), 70, arquivo);
    /*não fiz a verificação se tem 70 perguntas de fato, mas se optar faz isso:
    if (lidas != 70) {
        printf("Erro: esperava 70 perguntas, mas li %zu\n", lidas);
        return 1;
    }*/
    fclose(arquivo);
    printf("=== SHOW DO MILHÃO ===\n");
     // ----------------- Nível 1: 5 fáceis -----------------
    for (int i = 0; i < 5; i++) {
        idx = sorteio_perguntas(1, usadosFacil, &countFacil);
        mostra_pergunta(perguntas[idx], nr_questao, valor);
        printf("Sua resposta: ");
        scanf(" %c", &resposta);

        if (resposta == perguntas[idx].alt_correta) {
            printf("\nCerta resposta!\n");
            valor += 1000;
        } else {
            printf("Errou! Resposta correta era %c\n", perguntas[idx].alt_correta);
            return 0;
        }
        nr_questao++;
    }

    // ----------------- Nível 2: 5 médias -----------------
    for (int i = 0; i < 5; i++) {
        idx = sorteio_perguntas(2, usadosMedio, &countMedio);
        mostra_pergunta(perguntas[idx], nr_questao, valor);
        printf("Sua resposta: ");
        scanf(" %c", &resposta);

        if (resposta == perguntas[idx].alt_correta) {
            printf("\nCerta resposta!\n");
            valor += 10000;
        } else {
            printf("Errou! Resposta correta era %c\n", perguntas[idx].alt_correta);
            return 0;
        }
        nr_questao++;
    }

    // ----------------- Nível 3: 5 difíceis -----------------
    for (int i = 0; i < 5; i++) {
        idx = sorteio_perguntas(3, usadosDificil, &countDificil);
        mostra_pergunta(perguntas[idx], nr_questao, valor);
        printf("Sua resposta: ");
        scanf(" %c", &resposta);

        if (resposta == perguntas[idx].alt_correta) {
            printf("\nCerta resposta!\n");
            valor += 100000;
        } else {
            printf("Errou! Resposta correta era %c\n", perguntas[idx].alt_correta);
            return 0;
        }
        nr_questao++;
    }
    idx = sorteio_perguntas(4, usadosSuper, &countSuper); // nível 4 = super difícil
    mostra_pergunta(perguntas[idx], nr_questao, valor);
    printf("Sua resposta: ");
    scanf(" %c", &resposta);

    if (resposta == perguntas[idx].alt_correta) {
        printf("\nParabens, voce venceu o SHOW DO MILHAO!\n");
        printf("Seu premio eh de R$ 1.000.000\n");
    } else {
        printf("Errou! Resposta correta era %c\n", perguntas[idx].alt_correta);
    }
    return 0;
}

int sorteio_perguntas(int nivel, int usados[], int *usadosCount){
    int inicio, fim;
    int indice;
    int repetido;

    switch(nivel) {
        case 1: // fácil
            inicio = 0; fim = 19; break;
        case 2: // médio
            inicio = 20; fim = 39; break;
        case 3: // difícil
            inicio = 40; fim = 59; break;
        case 4: // super difícil
            inicio = 60; fim = 69; break;
        default:
            return -1; // nível inválido
    }

    int total = fim - inicio + 1;
    if (*usadosCount >= total) {
        // todas as perguntas desse nível já foram usadas
        return -1;
    }

    do {
        indice = inicio + rand() % total;
        repetido = 0;
        for (int i = 0; i < *usadosCount; i++) {
            if (usados[i] == indice) {
                repetido = 1;
                break;
            }
        }
    } while (repetido);

    usados[*usadosCount] = indice;
    (*usadosCount)++;

    return indice;
}

void mostra_pergunta(pergunta p, int nr, float valor) {
    printf("\n== ------------\n");
    printf("== Pergunta %d\n", nr);
    printf("== Voce possui um total acumulado de R$ %.2f ==\n", valor);
    printf("\n%s\n", p.descricao);
    printf("a) %s\n", p.alt[0]);
    printf("b) %s\n", p.alt[1]);
    printf("c) %s\n", p.alt[2]);
    printf("d) %s\n", p.alt[3]);
    printf("\n-- Ajuda --\n"); //falta implentar as ajudas (recursos)
    printf("~~~~~~~~~~~~~~~\n\n");
}