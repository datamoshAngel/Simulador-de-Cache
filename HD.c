#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "funcoesTP3.h"

void criaHDAleatorio(int tamanho){
    srand(time(NULL));
    FILE *arquivo = fopen("HDAleatorio.bin","wb");//criando o arquivo binário para armazenar os blocos de memória do HD
    BlocoMemoria *memoria;
    criarRAM_aleatoria(&memoria, tamanho);//criando sequencialmente os blocos de memória do HD com conteúdo aleatório, de forma similar à criação da RAM aleatória

    //escrevendo o conteúdo de cada bloco de memória do HD no arquivo binário, palavra por palavra
    fwrite(memoria, sizeof(BlocoMemoria), tamanho, arquivo);
    
    
    fclose(arquivo);

    free(memoria);
    
    fclose(arquivo);

}

void escreverHD(int endereco, BlocoMemoria conteudo){
    FILE *arquivo = fopen("HDAleatorio.bin","rb+");
    fseek(arquivo, endereco * sizeof(BlocoMemoria), SEEK_SET);//buscando a posição do bloco no HD para escrever o conteúdo atualizado

    fwrite(&conteudo, sizeof(BlocoMemoria), 1, arquivo);//preenchendo o HD com o conteúdo atualizado do bloco, palavra por palavra

    fclose(arquivo);
}

void lerHD(int endereco, BlocoMemoria *conteudo){
    FILE *arquivo = fopen("HDAleatorio.bin","rb");
    fseek(arquivo, endereco * sizeof(BlocoMemoria), SEEK_SET);//buscando a posição do bloco no HD para ler o conteúdo

    fread(conteudo, sizeof(BlocoMemoria), 1, arquivo);//preenchendo o bloco com o conteúdo lido do HD, palavra por palavra

    fclose(arquivo);
}