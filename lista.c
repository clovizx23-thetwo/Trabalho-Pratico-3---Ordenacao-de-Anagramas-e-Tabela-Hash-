#include <stdlib.h>
#include <string.h>
#include "lista.h"

Lista *listaCria() {
    Lista *lista = malloc(sizeof(Lista));
    if(lista == NULL){
        free(lista);
        return NULL;
    }

    lista->tamanho = 0;
    lista->cabeca = malloc(sizeof(Celula));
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
    if (lista == NULL) return -1;
    int i = 0;
    Celula *atual = lista->cabeca;

    while (atual->proxima != NULL) {
        atual = atual->proxima;
        if(strcmp(atual->palavra, palavra) == 0)
            return i;
        i++;
    }

    return -1;   

}


bool listaInsere(Lista *lista, char *palavra) {
    Celula *novaCelula = malloc(sizeof(Celula));
    if (novaCelula == NULL) return false;
    novaCelula->palavra = malloc(strlen(palavra) + 1);
    if (novaCelula->palavra == NULL) {
        free(novaCelula);
        return false;
    }

    strcpy(novaCelula->palavra, palavra);
    lista->ultima->proxima = novaCelula;
    novaCelula->proxima = NULL;

    return true;
}

bool listaRemove(Lista *lista, char *palavra) {
    return false;
}

bool listaInserirUnica(Lista *lista, char *palavra) { //só insere se a palavra não existe na lista;
    if(listaEncontrarItem(lista,palavra) == -1) 
        return listaInsere(lista,palavra);
    else return false;
}