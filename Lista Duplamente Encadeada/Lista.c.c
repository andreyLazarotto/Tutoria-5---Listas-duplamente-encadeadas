#include <stdio.h>
#include <stdlib.h>
#include "lista.h"

Lista* criar_lista() {
    Lista *l = (Lista*) malloc(sizeof(Lista));
    if (l != NULL) {
        l->inicio = NULL;
        l->fim = NULL;
        l->tamanho = 0;
    }
    return l;
}

int esta_vazia(Lista *lista) {
    return lista->tamanho == 0;
}

int tamanho_lista(Lista *lista) {
    return lista->tamanho;
}

void destruir_lista(Lista *lista) {
    Nodo *atual = lista->inicio;
    while (atual != NULL) {
        Nodo *prox = atual->proximo;
        destruir_nodo(atual);
        atual = prox;
    }
    free(lista);
}

int inserir_inicio(Lista *lista, int valor) {
    Nodo *n = criar_nodo(valor);
    if (n == NULL) return 0;

    if (esta_vazia(lista)) {
        lista->inicio = lista->fim = n;
    } else {
        n->proximo = lista->inicio;
        lista->inicio->anterior = n;
        lista->inicio = n;
    }

    lista->tamanho++;
    return 1;
}

int inserir_fim(Lista *lista, int valor) {
    Nodo *n = criar_nodo(valor);
    if (n == NULL) return 0;

    if (esta_vazia(lista)) {
        lista->inicio = lista->fim = n;
    } else {
        n->anterior = lista->fim;
        lista->fim->proximo = n;
        lista->fim = n;
    }

    lista->tamanho++;
    return 1;
}

void imprimir_inicio_fim(Lista *lista) {
    Nodo *atual = lista->inicio;
    while (atual != NULL) {
        printf("%d ", atual->valor);
        atual = atual->proximo;
    }
    printf("\n");
}

void imprimir_fim_inicio(Lista *lista) {
    Nodo *atual = lista->fim;
    while (atual != NULL) {
        printf("%d ", atual->valor);
        atual = atual->anterior;
    }
    printf("\n");
}

int remover_inicio(Lista *lista, int *valor) {
    if (esta_vazia(lista)) return 0;

    Nodo *rem = lista->inicio;
    *valor = rem->valor;

    if (lista->tamanho == 1) {
        lista->inicio = lista->fim = NULL;
    } else {
        lista->inicio = rem->proximo;
        lista->inicio->anterior = NULL;
    }

    destruir_nodo(rem);
    lista->tamanho--;
    return 1;
}

int remover_fim(Lista *lista, int *valor) {
    if (esta_vazia(lista)) return 0;

    Nodo *rem = lista->fim;
    *valor = rem->valor;

    if (lista->tamanho == 1) {
        lista->inicio = lista->fim = NULL;
    } else {
        lista->fim = rem->anterior;
        lista->fim->proximo = NULL;
    }

    destruir_nodo(rem);
    lista->tamanho--;
    return 1;
}

Nodo* buscar(Lista *lista, int valor) {
    Nodo *atual = lista->inicio;
    while (atual != NULL) {
        if (atual->valor == valor)
            return atual;
        atual = atual->proximo;
    }
    return NULL;
}

int inserir_posicao(Lista *lista, int valor, int pos) {
    if (pos < 0 || pos > lista->tamanho) return 0;

    if (pos == 0) return inserir_inicio(lista, valor);
    if (pos == lista->tamanho) return inserir_fim(lista, valor);

    Nodo *novo = criar_nodo(valor);
    if (!novo) return 0;

    Nodo *atual = lista->inicio;
    for (int i = 0; i < pos; i++)
        atual = atual->proximo;

    novo->anterior = atual->anterior;
    novo->proximo = atual;

    atual->anterior->proximo = novo;
    atual->anterior = novo;

    lista->tamanho++;
    return 1;
}

int remover_valor(Lista *lista, int valor) {
    Nodo *n = buscar(lista, valor);
    if (!n) return 0;

    if (n == lista->inicio)
        return remover_inicio(lista, &valor);

    if (n == lista->fim)
        return remover_fim(lista, &valor);

    n->anterior->proximo = n->proximo;
    n->proximo->anterior = n->anterior;

    destruir_nodo(n);
    lista->tamanho--;
    return 1;
}