#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#include "lista.h"
#include "tabelahash.h"

char *lerArquivo(FILE *arquivo);
char *tratarString(char original[]);
int contarPalavras(char *texto);
void ordenarPalavra(char *palavra);
Lista *listarPalavras(char *frase);

// Abre o arquivo passado no comando, limpa o texto, separa as palavras,
// agrupa os anagramas na tabela hash e imprime tudo em ordem alfabética.
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Informe o arquivo!\n");
        return 1;
    }

    FILE *arquivo = fopen(argv[1], "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo!\n");
        return 1;
    }

    char *textoOriginal = lerArquivo(arquivo);
    fclose(arquivo);

    if (textoOriginal == NULL) {
        printf("Erro ao ler arquivo!\n");
        return 1;
    }

    // Limpa o texto: deixa tudo minúsculo e tira o que não for letra ou espaço
    char *fraseNova = tratarString(textoOriginal);
    free(textoOriginal);

    if (fraseNova == NULL) {
        printf("Erro ao tratar texto!\n");
        return 1;
    }

    int nPalavras = contarPalavras(fraseNova);
    if (nPalavras == 0) {
        free(fraseNova);
        printf("Nenhuma palavra encontrada no arquivo!\n");
        return 0;
    }

    // Coloca cada palavra em uma lista na mesma ordem em que aparece no texto
    Lista *palavras = listarPalavras(fraseNova);
    free(fraseNova);

    if (palavras == NULL) {
        printf("Erro ao listar palavras!\n");
        return 1;
    }

    TabelaHASH tabela;
    // Cria a tabela com o dobro do número de palavras pra sobrar espaço e evitar colisões
    int capacidade = nPalavras * 2;//contabiliza as palavras ates de inicializar a tabela hash
    if (HashInicializar(&tabela, capacidade) != 1) {
        printf("Erro ao inicializar tabela hash!\n");
        listaLiberar(palavras);
        return 1;
    }

    // Para cada palavra, ordena uma cópia dela pra usar como chave na hash,
    // mas guarda a palavra original na lista para imprimir do jeito certo depois
    Celula *atual = palavras->cabeca->proxima;
    while (atual != NULL) {
        char *chave = malloc(strlen(atual->palavra) + 1);
        if (chave == NULL) {
            printf("Erro de alocacao de memoria!\n");
            listaLiberar(palavras);
            HashLiberar(&tabela);
            return 1;
        }

        strcpy(chave, atual->palavra);
        ordenarPalavra(chave);

        if (HashInserir(&tabela, chave, atual->palavra) == -1) {
            printf("Erro ao inserir palavra na tabela hash!\n");
            free(chave);
            listaLiberar(palavras);
            HashLiberar(&tabela);
            return 1;
        }

        free(chave);
        atual = atual->proxima;
    }

    HashImprimeNaOrdem(&tabela);

    listaLiberar(palavras);
    HashLiberar(&tabela);

    return 0;
}


 //Lê o arquivo inteiro para a memória, sem precisar saber o tamanho antes.
 //Começa com um espaço de 4 KB e vai dobrando conforme o texto não cabe mais.
 // Sugestão da IA
char *lerArquivo(FILE *arquivo) {
    if (arquivo == NULL) return NULL;

    size_t capacidade = 4096;
    size_t tamanho = 0;
    char *texto = malloc(capacidade);
    if (texto == NULL) return NULL;

    size_t lidos;
    // Vai lendo em pedaços e colando logo depois do que já foi lido (texto + tamanho).
    // O "- 1" serve para deixar sempre 1 espacinho livre no final para o '\0'
    while ((lidos = fread(texto + tamanho, 1, capacidade - tamanho - 1, arquivo)) > 0) {
        tamanho += lidos;

        // Se encheu o espaço disponível, dobra o tamanho do texto para caber mais
        if (capacidade - tamanho - 1 == 0) {
            capacidade *= 2;
            // Guarda em outro ponteiro primeiro para não perder o texto já lido se faltar memória
            char *novoTexto = realloc(texto, capacidade);
            if (novoTexto == NULL) {
                free(texto);
                return NULL;
            }
            texto = novoTexto;
        }
    }

    // Confere se o laço parou porque o arquivo acabou mesmo ou se deu erro na leitura
    if (ferror(arquivo)) {
        free(texto);
        return NULL;
    }

    // Fecha o texto com '\0' para virar uma string normal do C
    texto[tamanho] = '\0';
    return texto;
}


// Limpa o texto seguindo as regras do trabalho:
//passa tudo para minúsculo, joga fora acentos pontuação e números
// e troca quebras de linha e tabulações por um espaço simples.
char *tratarString(char original[]) {
    if (original == NULL) return NULL;

    size_t tamOriginal = strlen(original);
    char *tratada = malloc(tamOriginal + 1);
    if (tratada == NULL) return NULL;

    size_t contTratada = 0;
    for (size_t i = 0; i < tamOriginal; i++) {
        // Converte para unsigned char antes do tolower para não dar problema com letras acentuadas
        unsigned char c = (unsigned char)tolower((unsigned char)original[i]);

        if (c >= 'a' && c <= 'z') {
            tratada[contTratada++] = (char)c;
        } else if (c == ' ' || c == '\n' || c == '\r' || c == '\t') {
            // Troca quebras de linha e tabs por um único espaço para não grudar palavras diferentes
            if (contTratada > 0 && tratada[contTratada - 1] != ' ') {
                tratada[contTratada++] = ' ';
            }
        }
    }

    // Tira o espaço extra se o texto terminou com quebra de linha ou espaço no final
    if (contTratada > 0 && tratada[contTratada - 1] == ' ') {
        contTratada--;
    }

    tratada[contTratada] = '\0';
    return tratada;
}


// Ordena as letras da palavra em ordem alfabética usando Counting Sort.
void ordenarPalavra(char *palavra) {
    if (palavra == NULL) return;

    int contagem[26] = {0}; // 26 letras

    // Conta a frequência de cada letra
    for (int i = 0; palavra[i] != '\0'; i++) {
        if (palavra[i] >= 'a' && palavra[i] <= 'z') {
            contagem[palavra[i] - 'a']++;
        }
    }

    // Reconstrói a palavra ordenada
    int pos = 0;

    for (int i = 0; i < 26; i++) {
        while (contagem[i] > 0) {
            palavra[pos] = 'a' + i;
            pos++;
            contagem[i]--;
        }
    }

    palavra[pos] = '\0';
}

// Conta quantas palavras existem no texto já limpo.
// Usa 'emPalavra' para contar só quando uma nova palavra começa,
// assim não se confunde se o texto estiver vazio ou com vários espaços.
int contarPalavras(char *texto) {
    if (texto == NULL) return 0;

    int cont = 0;
    bool emPalavra = false;

    for (size_t i = 0; texto[i] != '\0'; i++) {
        if (texto[i] != ' ') {
            if (!emPalavra) {
                cont++;
                emPalavra = true;
            }
        } else {
            emPalavra = false;
        }
    }

    return cont;
}

// Quebra a frase limpa em palavras separadas e guarda todas em uma lista.
Lista *listarPalavras(char *frase) {
    if (frase == NULL) return NULL;

    Lista *lista = listaCria();
    if (lista == NULL) return NULL;

    // Usa strtok para separar a frase em palavras
    char *palavra = strtok(frase, " \t\n"); //Separa a string e retorna o primeiro item separado de " ", "\t" ou "\n"

    while (palavra != NULL) {
        if (!listaInsere(lista, palavra)) {
            listaLiberar(lista);
            return NULL;
        }
        // Pega a próxima palavra
        palavra = strtok(NULL, " \t\n");
    }

    return lista;
}
