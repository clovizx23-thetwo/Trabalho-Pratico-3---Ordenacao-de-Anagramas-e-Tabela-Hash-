#ifndef LISTA_H
#define LISTA_H

#include <stdbool.h>

typedef struct Celula Celula;

struct Celula {
    Celula *proxima;
    char *palavra;
};

typedef struct {
    int tamanho;
    Celula *cabeca;
    Celula *ultima;
} Lista;


Lista *listaCria();
bool listaInserirUnica(Lista *lista, char *palavra);
/*vai ter que percorrer a lista e ver se tem uma palavra igual
a que você quer inserir, só vai entrar se não tiver na lista ainda (que é minha parte da Hash).
Tem que manter a ordem de leitura das palavras.
*/
bool listaInsere(Lista *lista, char *palavra);
bool listaRemove(Lista *lista, char *palavra);
int listaEncontrarItem(Lista *lista, char *palavra);
void listaImprimir(Lista *lista);
void listaLiberar(Lista *lista);

#endif  