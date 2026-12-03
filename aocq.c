//achou o código preguiçoso? OTIMO faça o seu :D
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h> //biblioteca pra imprimir acento
#include "lista.h"

#define tamanhoNome 101

ListaEncadeada *criarListaDummy(ListaEncadeada *lista);
char *limparNome(char *nome);

int main () {
    SetConsoleOutputCP(65001); //comando pra imprimir acento
    SetConsoleCP(65001); //comando pra ler acento

    puts("\nOlá! Esse vai ser o sorteador para o Amigo Oculto Cartucho Queimado!\nPor favor insira os nomes dos participantes e, quando acabar, digite \"0\"\n\n");
    puts("Escreva o nome do primeiro integrante:");
    ListaEncadeada *listaNomes = criarLista();
    char nome[tamanhoNome];

    while(16){
        if(strcmp(nome, "0\n") == 0){
            if(tamanho(listaNomes) == 0){
                puts("A lista  está vazia... dejesa encerrar o programa?\n        S / N");
                char resposta;

                while(1){
                scanf("%c", &resposta);
                    if(resposta == 'S' || resposta == 's')
                        return 0;
                    else if (resposta == 'N' || resposta == 'n'){
                        puts("Ok, então escreva os nomes das pessoas e, quando tiver escrito o de todo mundo digite 0");
                        strcpy(nome, limparNome(nome));
                        break;
                    }
                    puts("Não entendi...\nDeseja encerrar o programa?\n        S / N");
                }
            } else if (tamanho(listaNomes) == 1) {
                puts("Só uma pessoa? Chama seus amigos uai\n...O que? você... não tem? uh...\n\nDejesa adicionar mais pessoas?\n        S / N");
                char resposta;
                while(1){
                scanf("%c", &resposta);
                    if(resposta == 'S' || resposta == 's'){
                        puts("Escreva o nome:");
                        strcpy(nome, limparNome(nome));
                        break;
                    }
                    else if (resposta == 'N' || resposta == 'n')
                        return 1; //não ter amigos é um problema :P
                    puts("Uh... Não entendi...\nDeseja Adicionar mais pessoas?\n        S / N");
                }
            } else if(tamanho(listaNomes) == 2) {
                puts("Você realmente acha que vai dar certo com duas pessoas?\n......\n\nDejesa adicionar mais pessoas?\n        S / N");
                char resposta;
                while(1){
                scanf("%c", &resposta);
                    if(resposta == 'S' || resposta == 's'){ // Se sim, ele vai pro ELSE
                        strcpy(nome, limparNome(nome));
                        puts("Coloque o nome da terceira pessoa:"); 
                        break;
                    }
                    else if (resposta == 'N' || resposta == 'n'){
                        puts("...Você realmente quer jogar com duas pessoas?\n     S / N");
                        char respostinha;
                        while(1){
                            scanf("%c", &respostinha);
                            if(respostinha == 'S' || respostinha == 's'){
                                puts("Tem doido pra tudo, né");
                                break;
                            }
                            else if (respostinha == 'N' || respostinha == 'n'){
                                puts("ata");
                                return 0;
                            }
                            puts("Uh... Não entendi...\nDeseja Adicionar mais pessoas?\n        S / N");
                        }
                    }
                    puts("Uh... Não entendi...\nDeseja Adicionar mais pessoas?\n        S / N");
                }
            } else {
                puts("Essas serão as pessoas que anotei até agora:");
                for(int i = 0; i < tamanho(listaNomes); i++){
                    // strcpy(nome, obterPosicao(listaNomes, i));
                    printf("%s\n", obterPosicao(listaNomes, i));
                } puts("\nDeseja adicionar mais uma pessoa?\n       S / N");
                char resposta;
                while(1){
                    scanf("%c", &resposta);
                    if(resposta == 'S' || resposta == 's')
                        break;
                    else if (resposta == 'N' || resposta == 'n')
                        goto sorteio;
                    puts("Não entendi...\nDeseja adicionar mais alguma pessoa?\n        S / N");
                }
            }
        }
        
        fgets(nome, tamanhoNome, stdin); //variável para armazenar, tamanho max da string, de onde vai ler
        if(strcmp(nome, "0\n") != 0)
            inserirFim(listaNomes, nome);
    }

    
    // Não sei por que que tá imprimindo tudo 0
    sorteio:
        criarListaDummy(listaNomes);

        for(int i = 0; i < tamanho(listaNomes); i++){
                printf("%2d - %s\n", i, obterPosicao(listaNomes, i + 1));
            }
    
        puts("Digite apenas o número que vem à esquerda do SEU nome.");
        //int numeroPessoa;


    /* printf("%s", nome); */

    return 0;
}

ListaEncadeada *criarListaDummy(ListaEncadeada *lista){
    ListaEncadeada *listaDummy = criarLista();
    for(int i = 0; i < tamanho(lista); i++){
        if(i == 0)
            inserirInicio(listaDummy, obterInicio(lista)); 
        else if(i == tamanho(lista) - 1)
            inserirFim(listaDummy, obterFim(lista)); 
        else if(i > 0 && i < tamanho(lista)){
            Nodo *aux = lista->primeiro;
            for(int a = 1; a < i; i++)
                aux = aux->proximo;
            inserirFim(listaDummy, aux->valor);
        }
    }
    return listaDummy;
} 

char *limparNome(char *nome){
    int tamanhoDoNome = strlen(nome);
    for(int i = 1; i < tamanhoDoNome;i++){
        nome[i] = '\0';
    }
    nome[0] = 0;

    return nome;
}
    

/* Comandos para comentar:
   shift + alt + a comenta em bloco
   ctrl + ; (ou crtl + /) comenta em linha */