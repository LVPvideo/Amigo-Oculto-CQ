#ifndef LISTA_H
#define LISTA_H

#include <stdio.h>
#include <stdlib.h>

int erroId = 0; // 0: sem erro; 
                // 1: sem memória; 
                // 2: lista vazia;
                // 3: posição inválida

typedef char* TipoItem;

typedef struct NODO {
    TipoItem valor;
    struct NODO *proximo;
} Nodo;

typedef struct ListaEncadeada {
    Nodo *primeiro, *ultimo;
    int quantos;
} ListaEncadeada;

/*Prévia sla pra q q serve isso, mas dá certo*/

Nodo* criarNodo(TipoItem valor);
ListaEncadeada* criarLista();
int tamanho(ListaEncadeada *lista);
bool vazia(ListaEncadeada *lista);
void inserirInicio(ListaEncadeada *lista, TipoItem valor);
void inserirFim(ListaEncadeada *lista, TipoItem valor);
void inserirPosicao(ListaEncadeada *lista, TipoItem valor, int posicao);
TipoItem removerInicio(ListaEncadeada *lista);
TipoItem removerFim(ListaEncadeada *lista);
TipoItem removerPosicao(ListaEncadeada *lista, int posicao);
TipoItem obterInicio(ListaEncadeada *lista);
TipoItem obterFim(ListaEncadeada *lista);
TipoItem obterPosicao(ListaEncadeada *lista, int posicao);
void destruir(ListaEncadeada **lista);

#endif

Nodo *criarNodo(TipoItem valor) {
    Nodo *novo = (Nodo *) malloc(sizeof(Nodo));
    if (novo == NULL)
        return NULL;
    novo->valor = valor;
    novo->proximo = NULL;

    return novo;
}

ListaEncadeada* criarLista() {
    ListaEncadeada* lista = (ListaEncadeada *) malloc(sizeof(ListaEncadeada));
    if (lista == NULL) // não tem memória
        return NULL;
    
    lista->primeiro = lista->ultimo = NULL;
    lista->quantos = 0;

    return lista;
}

int tamanho(ListaEncadeada *lista) {
    if (lista == NULL)
        return 0;
    return lista->quantos;
}

bool vazia(ListaEncadeada *lista) {
    if (lista == NULL)
        return true;
    return (tamanho(lista) == 0);
}

void inserirInicio(ListaEncadeada *lista, TipoItem valor) {
    if (lista == NULL)
        return;
    Nodo *novo = criarNodo(valor);

    if (novo == NULL) // não tem memória
        return;

    if (vazia(lista)) 
        lista->primeiro = lista->ultimo = novo;
    else {
        novo->proximo = lista->primeiro;
        lista->primeiro = novo;
    }

    lista->quantos++;
}

void inserirFim(ListaEncadeada *lista, TipoItem valor){
    if(lista == NULL){
        erroId = 4;
        return;
    }
    Nodo *novo = criarNodo(valor);
    if(novo == NULL){
        erroId = 1;
        return;
    }
    if(vazia(lista)){
        lista->primeiro = lista->ultimo = novo;
        lista->quantos++;
    }
    else{
        lista->ultimo->proximo = novo;
        lista->ultimo = novo;
        lista->quantos++;
    }
}

void inserirPosicao(ListaEncadeada *lista, TipoItem valor, int posicao){
    if(posicao == 0)
        inserirInicio(lista, valor); 
    else if(posicao == tamanho(lista))
        inserirFim(lista, valor);
    else if(posicao > 0 && posicao < tamanho(lista)){
        Nodo *novo = criarNodo(valor);
        if(novo == NULL){
            erroId = 1;
            return;
        }
        Nodo *aux = lista->primeiro;
        for(int i = 1; i < posicao; i++)
            aux = aux->proximo;

        novo->proximo = aux->proximo;
        aux->proximo = novo;

        lista->quantos++;
    }
    else
        erroId = 3;
}

TipoItem removerFim(ListaEncadeada *lista) {
	if (lista == NULL || vazia(lista)) {
		erroId = 2;
		return NULL;
	}

	Nodo *remover = lista->ultimo;
	TipoItem valor = remover->valor;

	if (lista->quantos == 1) {
		lista->primeiro = NULL;
		lista->ultimo = NULL;
	}
	else {
		Nodo *penultimo = lista->primeiro;

		while (penultimo->proximo != lista->ultimo) {
			penultimo = penultimo->proximo;
		}

		penultimo->proximo = NULL;
		lista->ultimo = penultimo;
	}

	free(remover);
	lista->quantos--;

	return valor;
}

TipoItem removerInicio(ListaEncadeada *lista) {
    if (lista == NULL || vazia(lista)) {
        erroId = 2;
        return NULL;
    }

    Nodo *remover = lista->primeiro;
    TipoItem valor = remover->valor;

    lista->primeiro = remover->proximo;

    if (lista->quantos == 1) {
        lista->ultimo = NULL;
    }

    free(remover);
    lista->quantos--;

    return valor;
}

TipoItem removerPosicao(ListaEncadeada *lista, int posicao){
    if(posicao == 0)
        return removerInicio(lista); 
    else if(posicao == tamanho(lista) - 1)
        return removerFim(lista);
    else if(posicao > 0 && posicao < tamanho(lista)){
        Nodo *aux = lista->primeiro;

        for(int i = 1; i < posicao; i++)
            aux = aux->proximo;

        Nodo *remover = aux->proximo;
        TipoItem valor = remover->valor;

        aux->proximo = remover->proximo;
        if (remover == lista->ultimo) {
            lista->ultimo = aux;
        }

        free(remover);
        lista->quantos--;

        return valor;
    }
    else {
        erroId = 3;
        return NULL;
    }
}

TipoItem obterInicio(ListaEncadeada *lista){
    if (vazia(lista)){ 
        erroId = 2;  
        return NULL; 
    } else 
        return lista->primeiro->valor; 
}

TipoItem obterFim(ListaEncadeada *lista) {
    if(vazia(lista)){
        erroId = 2;
        return NULL;
    } else
        return lista->ultimo->valor;
}

TipoItem obterPosicao(ListaEncadeada *lista, int posicao) {
    if(posicao == 0)
        return obterInicio(lista); 
    else if(posicao == tamanho(lista) - 1)
        return obterFim(lista);
    else if(posicao > 0 && posicao < tamanho(lista)){
        Nodo *aux = lista->primeiro;
        for(int i = 1; i < posicao; i++)
            aux = aux->proximo;
        return aux->valor;
    }
    erroId = 3;
    return NULL;
}

void destruir(ListaEncadeada **lista){
    if(lista == NULL || *lista == NULL)
        return;
    else{
        Nodo *atual = (*lista)->primeiro;
        while(atual != NULL){
            Nodo *proximo = atual->proximo;
            free(atual);
            atual = proximo;
        }
        
        free(*lista);
        *lista = NULL; 
    }
}