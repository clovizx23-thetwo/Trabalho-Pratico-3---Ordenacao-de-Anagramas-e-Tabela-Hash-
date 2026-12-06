#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lista.h"

Lista *listaCria() {
    Lista *lista = malloc(sizeof(Lista));
    if (lista == NULL) {
        return NULL;
    }

    lista->cabeca = malloc(sizeof(Celula));
    if (lista->cabeca == NULL) {
        free(lista);
        return NULL;
    }

    lista->cabeca->proxima = NULL;
    lista->cabeca->palavra = NULL;
    lista->tamanho = 0;
    lista->ultima = lista->cabeca;

    return lista;
}

void listaLiberar(Lista *lista) {
    if (lista == NULL) return;

    Celula *atual = lista->cabeca;

    while (atual != NULL) {
        Celula *proxima = atual->proxima;
        free(atual->palavra);
        free(atual);
        atual = proxima;
    }

    free(lista);
}

int listaEncontrarItem(Lista *lista, char *palavra) { //retorna o indice e -1 se nao encontrar
    if (lista == NULL || palavra == NULL || lista->cabeca == NULL) return -1;
    int i = 0;
    Celula *atual = lista->cabeca->proxima;

    while (atual != NULL) {
        if (strcmp(atual->palavra, palavra) == 0)
            return i;
        atual = atual->proxima;
        i++;
    }

    return -1;
}

bool listaInsere(Lista *lista, char *palavra) {
    if (lista == NULL || palavra == NULL) return false;

    Celula *novaCelula = malloc(sizeof(Celula));
    if (novaCelula == NULL) return false;
    novaCelula->palavra = malloc(strlen(palavra) + 1);
    if (novaCelula->palavra == NULL) {
        free(novaCelula);
        return false;
    }

    strcpy(novaCelula->palavra, palavra);
    novaCelula->proxima = NULL;

    lista->ultima->proxima = novaCelula;
    lista->ultima = novaCelula;
    lista->tamanho++;

    return true;
}

bool listaRemove(Lista *lista, char *palavra) {
    if (lista == NULL || palavra == NULL || lista->cabeca == NULL) return false;

    Celula *anterior = lista->cabeca;
    Celula *atual = lista->cabeca->proxima;

    while (atual != NULL) {
        if (strcmp(atual->palavra, palavra) == 0) {
            anterior->proxima = atual->proxima;
            if (atual == lista->ultima) {
                lista->ultima = anterior;
            }
            free(atual->palavra);
            free(atual);
            lista->tamanho--;
            return true;
        }
        anterior = atual;
        atual = atual->proxima;
    }

    return false;
}

int listaInserirUnica(Lista *lista, char *palavra) { //só insere se a palavra não existe na lista;
    
    if(listaEncontrarItem(lista, palavra) == -1){
        
        bool verificador = listaInsere(lista, palavra);
        
        //verifica em 'bool' se inseriu e retorna em 'int'
        if(verificador == false)
            return -1;//não
        else
            return 1;//sim
    }
    else
        return 0;//não inseriu por que já existe, retorna 0
}

void listaImprimir(Lista *lista) {
    if (lista == NULL || lista->cabeca == NULL) return;

    Celula *atual = lista->cabeca->proxima;
    while (atual != NULL) {
        printf("%s", atual->palavra);
        if (atual->proxima != NULL) {
            printf(" ");
        }
        atual = atual->proxima;
    }
}
