#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TAMANHO_FRASE 1000
//#include <time.h>
#include "lista.h"
//#include "tabelahash.h"

char * tratarString(char[]);
int contarPalavras(char * texto);
void ordenarPalavra(char *palavra);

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

   char frase[TAMANHO_FRASE];
   while (fgets(frase, sizeof(frase), arquivo) != NULL) {
        printf("%s", frase);
   }
   fclose(arquivo);  


   printf("\n");
   char * fraseNova = tratarString(frase);

   int nPalavras = contarPalavras(fraseNova);

   printf("%s\n%d\n",fraseNova, nPalavras);


   return 0; 
} 

char * tratarString(char original[]) {
   char * tratada = malloc(sizeof(char) * (strlen(original) + 1));
   int contTratada = 0;
   for (int i = 0; i < strlen(original); i++) {
      original[i]  = tolower(original[i]);
      if (original[i] == ' ' || (original[i] >= 'a' && original[i] <= 'z')) {
         tratada[contTratada] = original[i];
         contTratada++;
      }
   }

   tratada[contTratada] = '\0';
   return tratada;
   
}

void ordenarPalavra(char *palavra) {
    int contagem[26] = {0}; // 26 letras

    // Conta a frequência de cada letra
    for (int i = 0; palavra[i] != '\0'; i++) {
        contagem[palavra[i] - 'a']++;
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

int contarPalavras(char * texto) {
   if(texto == NULL) return 0;
   int cont = 1;
   for (int i = 0; i < strlen(texto); i++) {
      if (texto[i] == ' ')
         cont++;
   }
   return cont;   
}

Lista *listarPalavras(char *frase) {

    if (frase == NULL) return NULL;

    Lista *lista = criarLista();

    if (lista == NULL) return NULL;

    char *palavra = strtok(frase, " \t\n"); //Separa a string e retorna o primeiro item separado de " ", "\t" ou "\n"

    while (palavra != NULL) {
      listaInsere(lista, palavra);
      palavra = strtok(NULL, " \t\n");
    }

    return lista;
}