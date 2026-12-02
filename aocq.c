//achou o código preguiçoso? OTIMO faça o seu :D
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h> //biblioteca pra imprimir acento
#include "lista.h"

#define tamanhoNome 101

int main () {
    SetConsoleOutputCP(65001); //comando pra imprimir acento
    SetConsoleCP(65001); //comando pra ler acento

    puts("\nOlá! Esse vai ser o sorteador para o Amigo Oculto Cartucho Queimado!\nPor favor insira os nomes dos participantes e, quando acabar, digite \"0\"\n\n");
    puts("Escreva o nome do primeiro integrante:");
    ListaEncadeada *listaNomes = criarLista();
    char nome[tamanhoNome];

    while(strcmp(nome, "0\n") != 0){
        fgets(nome, tamanhoNome, stdin); //variável para armazenar, tamanho max da string, de onde vai ler
        inserirFim(listaNomes, nome);
    }

    /* printf("%s", nome); */

    return 0;
}


/* Comandos para comentar:
   shift + alt + a comenta em bloco
   ctrl + ; (ou crtl + /) comenta em linha */