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
void mostra_pergunta(pergunta p, int nr, float valor, int* pular, int* plateia, int*universitario, int* carta);
void pularquestao(int nivel, int usados[], int *usadosCount, int *idx, int*pular);
void ajudaplateia(pergunta perguntas[], int*idx, int * plateia );
void ajudauniversitario(pergunta perguntas[], int*idx, int*universitario);
void ajudacarta(pergunta perguntas[], int*idx, int*carta);
int main() {
    float valor = 0; //valor que o participante está ganhando
    pergunta perguntas[70]; //vetor do struct para receber as perguntas do arquivo
    int nr_questao = 1; // mostra em qual alternativa o participante já está
    char resposta;
    // arrays e contadores para marcar perguntas já usadas em cada nível
    int usadosFacil[20], usadosMedio[20], usadosDificil[20], usadosSuper[10];
    int countFacil = 0, countMedio = 0, countDificil = 0, countSuper = 0;
    int idx;

    // defini as variaveis e os seus ponteiros:
    int ValorPular = 3;
    int *pular = &ValorPular;
    int ValorPlateia  =3;
    int *plateia = &ValorPlateia;
    int ValorUniversitario = 3;
    int *universitario = &ValorUniversitario;
    int ValorCarta = 3;
    int *carta = &ValorCarta;
    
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
    printf("=== SHOW DO MILHAO ===\n");
     // ----------------- Nível 1: 5 fáceis -----------------
    for (int i = 0; i < 5; i++) {
        idx = sorteio_perguntas(1, usadosFacil, &countFacil);
        mostra_pergunta(perguntas[idx], nr_questao, valor, pular, plateia, universitario, carta);
        printf("Sua resposta: ");
        scanf(" %c", &resposta);
        
        // verifica se a resposta é um 'numero':
        do
        {
            switch (resposta)
            {
            case '1':
                if(*pular >0){
                    pularquestao(1, usadosFacil, &countFacil, &idx, pular);
                    mostra_pergunta(perguntas[idx], nr_questao, valor, pular, plateia, universitario, carta);
                }
                else{
                    printf("\nseu pular pergunta acabou!!!\n"); 
                }
                break;
                
            case '2':
                if(*plateia > 0){
                    ajudaplateia(perguntas, &idx, plateia);
                    mostra_pergunta(perguntas[idx], nr_questao, valor, pular, plateia, universitario, carta);

                }
                else{
                    printf("\nsua ajuda a plateia acabou!!!\n");
                }

                break;

            case '3':
                if(*universitario >0){
                    ajudauniversitario(perguntas, &idx,universitario);  
                    mostra_pergunta(perguntas[idx], nr_questao, valor, pular, plateia, universitario, carta);
                }
                else{
                    printf("\na sua ajuda universitaria acabaou!!!\n");
                }
                break;

            case '4':
                if(*carta > 0){
                    ajudacarta(perguntas,&idx, carta);
                }
                else{
                    printf("\nsuas cartas acabaram!!!\n");
                }

                break;
            case '5':
                printf("\nVoce decidiu parar!!!\n");
                printf("Seu premio total foi de R$ %.2f\n", valor);
                return 0;
                
                break;

            }

        if (resposta == '1' || resposta == '2' || resposta == '3' || resposta == '4') {
            printf("\nSua resposta: ");
            scanf(" %c", &resposta);
    }
        }while (resposta == '1' || resposta == '2' || resposta == '3' || resposta == '4' || resposta == '5');
        
        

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
        mostra_pergunta(perguntas[idx], nr_questao, valor, pular, plateia, universitario, carta);
        printf("Sua resposta: ");
        scanf(" %c", &resposta);
         
        // verifica se a resposta é um 'numero':
        do
        {
            switch (resposta)
            {
            case '1':
                if(*pular >0){
                    pularquestao(2, usadosMedio, &countMedio, &idx, pular);
                    mostra_pergunta(perguntas[idx], nr_questao, valor, pular, plateia, universitario, carta);
                }
                else{
                    printf("\nseu pular pergunta acabou!!!\n"); 
                }
                break;
                
            case '2':
                if(*plateia > 0){
                    ajudaplateia(perguntas, &idx, plateia);
                    mostra_pergunta(perguntas[idx], nr_questao, valor, pular, plateia, universitario, carta);

                }
                else{
                    printf("\nsua ajuda a plateia acabou!!!\n");
                }

                break;

            case '3':
                if(*universitario >0){
                    ajudauniversitario(perguntas, &idx,universitario);  
                    mostra_pergunta(perguntas[idx], nr_questao, valor, pular, plateia, universitario, carta);
                }
                else{
                    printf("\na sua ajuda universitaria acabaou!!!\n");
                }
                break;

            case '4':
                if(*carta > 0){
                    ajudacarta(perguntas,&idx, carta);
                }
                else{
                    printf("\nsuas cartas acabaram!!!\n");
                }

                break;
            case '5':
                printf("\nVoce decidiu parar!!!\n");
                printf("Seu premio total foi de R$ %.2f\n", valor);
                return 0;
                
                break;

            }

        if (resposta == '1' || resposta == '2' || resposta == '3' || resposta == '4') {
            printf("\nSua resposta: ");
            scanf(" %c", &resposta);
    }
        }while (resposta == '1' || resposta == '2' || resposta == '3' || resposta == '4' || resposta == '5');
        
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
        mostra_pergunta(perguntas[idx], nr_questao, valor, pular, plateia, universitario, carta);
        printf("Sua resposta: ");
        scanf(" %c", &resposta);
        
        // verifica se a resposta é um 'numero':
        do
        {
            switch (resposta)
            {
            case '1':
                if(*pular >0){
                    pularquestao(3, usadosDificil, &countDificil, &idx, pular);
                    mostra_pergunta(perguntas[idx], nr_questao, valor, pular, plateia, universitario, carta);
                }
                else{
                    printf("\nseu pular pergunta acabou!!!\n"); 
                }
                break;
                
            case '2':
                if(*plateia > 0){
                    ajudaplateia(perguntas, &idx, plateia);
                    mostra_pergunta(perguntas[idx], nr_questao, valor, pular, plateia, universitario, carta);

                }
                else{
                    printf("\nsua ajuda a plateia acabou!!!\n");
                }

                break;

            case '3':
                if(*universitario >0){
                    ajudauniversitario(perguntas, &idx,universitario);  
                    mostra_pergunta(perguntas[idx], nr_questao, valor, pular, plateia, universitario, carta);
                }
                else{
                    printf("\na sua ajuda universitaria acabou!!!\n");
                }
                break;

            case '4':
                if(*carta > 0){
                    ajudacarta(perguntas,&idx, carta);
                }
                else{
                    printf("\nsuas cartas acabaram!!!\n");
                }

                break;
            case '5':
                printf("\nVoce decidiu parar!!!\n");
                printf("Seu premio total foi de R$ %.2f\n", valor);
                return 0;
                
                break;

            }

        if (resposta == '1' || resposta == '2' || resposta == '3' || resposta == '4') {
            printf("\nSua resposta: ");
            scanf(" %c", &resposta);
    }
        }while (resposta == '1' || resposta == '2' || resposta == '3' || resposta == '4' || resposta == '5');
        

        if (resposta == perguntas[idx].alt_correta) {
            printf("\nCerta resposta!\n");
            valor += 100000;
        } else {
            printf("Errou! Resposta correta era %c\n", perguntas[idx].alt_correta);
            return 0;
        }
        nr_questao++;
    }

    // ----------nível 4 = super difícil------------------
    
    idx = sorteio_perguntas(4, usadosSuper, &countSuper); 
    mostra_pergunta(perguntas[idx], nr_questao, valor, pular, plateia, universitario, carta);
    printf("Sua resposta: ");
    scanf(" %c", &resposta);
        
    // verifica se a resposta é um 'numero':
    do
    {
        switch (resposta)
        {
            case '1':
                if(*pular >0){
                pularquestao(4, usadosSuper, &countSuper, &idx, pular);
                mostra_pergunta(perguntas[idx], nr_questao, valor, pular, plateia, universitario, carta);
                }
                else{
                    printf("\nseu pular pergunta acabou!!!\n"); 
                }
            break;
                
            case '2':
                if(*plateia > 0){
                    ajudaplateia(perguntas, &idx, plateia);
                    mostra_pergunta(perguntas[idx], nr_questao, valor, pular, plateia, universitario, carta);

                }
                else{
                    printf("\nsua ajuda a plateia acabou!!!\n");
                }

                break;

            case '3':
                if(*universitario >0){
                    ajudauniversitario(perguntas, &idx,universitario);  
                    mostra_pergunta(perguntas[idx], nr_questao, valor, pular, plateia, universitario, carta);
                }
                else{
                    printf("\na sua ajuda universitaria acabou!!!\n");
                }
                break;

            case '4':
                if(*carta > 0){
                    ajudacarta(perguntas,&idx, carta);
                }
                else{
                    printf("\nsuas cartas acabaram!!!\n");
                }

                break;
            case '5':
                printf("\nVoce decidiu parar!!!\n");
                printf("Seu premio total foi de R$ %.2f\n", valor);
                return 0;
                
                break;

            }

        if (resposta == '1' || resposta == '2' || resposta == '3' || resposta == '4') {
            printf("\nSua resposta: ");
            scanf(" %c", &resposta);
    }
        }while (resposta == '1' || resposta == '2' || resposta == '3' || resposta == '4' || resposta == '5');
        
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

void mostra_pergunta(pergunta p, int nr, float valor, int *pular,int* plateia, int* universitario, int* carta) {
    printf("\n== ------------\n");
    printf("== Pergunta %d\n", nr);
    printf("== Voce possui um total acumulado de R$ %.2f ==\n", valor);
    printf("\n%s\n", p.descricao);
    printf("a) %s\n", p.alt[0]);
    printf("b) %s\n", p.alt[1]);
    printf("c) %s\n", p.alt[2]);
    printf("d) %s\n", p.alt[3]);
    printf("\n-- Ajuda --\n"); //falta implentar as ajudas (recursos)
    printf("[1] Pular Pergunta (%dx)\n",*pular);
    printf("[2] Pedir ajuda a plateia (%dx)\n",*plateia);
    printf("[3] Pedir ajuda aos universitarios (%dx)\n",*universitario);
    printf("[4] Pedir ajuda as cartas (%dx)\n",*carta);
    printf("[5] Parar\n");
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");

}

void pularquestao(int nivel, int usados[], int *usadosCount, int *idx, int*pular){
    printf("\n\n\n");
    // aqui ele apenas chama a função de sortear novamente:
    *idx =  sorteio_perguntas (nivel,usados,usadosCount);
    *pular -= 1;
}

void ajudaplateia(pergunta perguntas[], int*idx, int * plateia ){
    int i;
    char opcoes[] = {'a','b','c','d'};
    char resposta[30];
    char correto = perguntas[*idx].alt_correta;
    char errada;
    int total = 30;
    int j;
    char temp;
    // como é 40% das alternativas teram que ser verdadeiras fiz uma variavel com de tamanho 12
    // fiz só para percorrer o vetor:
    int  certas = total * 0.4;


    for(i=0; i<certas; i++ ){
        resposta[i] = correto;
    }

    //completar o resto com as erradas:

    for(i = certas; i<total; i++){
        do
        {
            errada = opcoes[(rand()%4)];
        } while (errada == correto);            // aqui eu vejo se o aleatorio por acaso é a alternativa correta,
        resposta[i] = errada;                   // caso seja ele repete o processo
        
    }

    // embaralhar:

    for (i = 0; i< 30; i++){
        j = (rand())%total;
        temp = resposta[i];
        resposta[i] = resposta [j];
        resposta[j] = temp; 
    }
    int cont[4] = {0,0,0,0};
    for(i = 0; i < total; i++) {
        if (resposta[i] == 'a') cont[0]++;
        else if (resposta[i] == 'b') cont[1]++;
        else if (resposta[i] == 'c') cont[2]++;
        else if (resposta[i] == 'd') cont[3]++;
    }
    printf("\nResposta da plateia:\n");

    for(i=0; i<4; i++){
        printf("%c = %d pessoas\n", opcoes[i], cont[i]);
    }
    
    *plateia -=1;
}

void ajudauniversitario(pergunta perguntas[], int*idx, int*universitario){
    char opcoes[]= {'a', 'b', 'c', 'd'};
    char resposta [3];
    int total = 3;
    int i, j;
    char temp;

    for(i=0 ; i<2; i++){
        resposta[i] = perguntas[*idx].alt_correta;
    }

    do
    {
        resposta[2] = opcoes[(rand())%4];
    } while (resposta[2]== perguntas[*idx].alt_correta);

    //embaralhar

    for(i=0; i< total;i++){
        j = (rand())%total;
        temp = resposta[i];
        resposta[i] = resposta[j];
        resposta[j] = temp;
    }

    // printar:
    printf("\nOs universitarios:\n");

    for(i=0; i<total; i++){
         int indice = resposta[i] - 'a';
        printf("%c) %s\n", resposta[i], perguntas[*idx].alt[indice]);
    }
       
    
    *universitario -= 1;
}

void ajudacarta(pergunta perguntas[], int*idx, int*carta){
    char opcoes [] = {'a', 'b', 'c', 'd'};
    int i;
    int cartasorteada= (rand())%4;
    int total = 4;
    int aux [4] = {0};
    int qtd_mostrar = total - cartasorteada;
    int indice = perguntas[*idx].alt_correta - 'a';
    aux [indice] = 1; 
    int mostradas = 0;
    mostradas++;


    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
    printf("\nSua carta foi %d:\n", (cartasorteada));

    for(i=0; i<total && mostradas < qtd_mostrar; i++){
        if(i!= indice){
            aux[i] = 1;
            mostradas ++;
        }
    }
      
    
    for(i=0; i< 4; i++){
        if(aux[i]>0){
            printf("%c) %s\n", opcoes[i], perguntas[*idx].alt[i]);

        }
    }

    *carta -=1;
}
