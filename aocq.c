//achou o código preguiçoso? OTIMO faça o seu :D
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct lista{
    char nome[101][101];
    int tamanholista;
} lista;

lista participantes;

int main () {
    participantes.tamanholista = 0;

    printf('Olá! Esse vai ser o sorteador para o Amigo Oculto Cartucho Queimado!\nPor favor insira os nomes dos participantes e, quando acabar, digite "0"\n\n');

    char nomeParticipante[101];
    int tamanho;

    while(strcmp(nomeParticipante, "0") != 0){
        scanf("%s", nomeParticipante);
        tamanho = strlen(nomeParticipante);
        listaNomes(nomeParticipante, participantes, tamanho);
    }

    
    
}

void listaNomes(char *nome, lista list, int tamanhoNome){
    /* if(nome == NULL || list == NULL){
        puts("Erro ao criar a lista!\n    por favor, reinicie o programa.\n");
    } */
    for(int i = 0; i < tamanhoNome; i++){
        participantes.nome[i][participantes.tamanholista] = nome[i];
    }
    participantes.tamanholista++;
}


/* Comandos para comentar:
   shift + alt + a comenta em bloco
   ctrl + ; (ou crtl + /) comenta em linha */