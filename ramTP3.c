#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "funcoesTP3.h"


BlocoMemoria* criarRAM(int tamanho) {
	BlocoMemoria* memoria = malloc(sizeof(BlocoMemoria) * tamanho);
	return memoria;
}

void criarRAM_vazia(BlocoMemoria** memoria, int tamanho) {
	*memoria = criarRAM(tamanho);
	for(int i = 0; i < tamanho; i++){
		(*memoria)[i].endBloco = i;
        for(int j = 0; j < 4; j++){
            (*memoria)[i].palavras[j] = 0;
        }
    }
}

void criarRAM_aleatoria(BlocoMemoria** memoria, int tamanho) {
    srand(time(NULL));
	*memoria = criarRAM(tamanho);
	for(int i = 0; i < tamanho; i++){
		(*memoria)[i].endBloco = i;
        for(int j = 0; j < 4; j++){
            (*memoria)[i].palavras[j] = rand();
        }
    }
}

void setDado (BlocoMemoria ** memoria, int endereco, BlocoMemoria conteudo) {
	(*memoria)[endereco] = conteudo;
}
	
BlocoMemoria getDado(BlocoMemoria *memoria, int endereco) {
	return memoria[endereco];
}
void imprimir(BlocoMemoria *memoria, int tamanho) {
	printf("\nConteudo da RAM\n");
	for(int i = 0; i < tamanho; i++)
		imprimirBloco(memoria[i]);
    
}

void imprimirBloco(BlocoMemoria bloco){
    for(int i = 0; i < 4; i++){
        printf("%d ", bloco.palavras[i]);
    }
}