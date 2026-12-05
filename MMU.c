#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "funcoesTP3.h"

#define LAMBDA 0 // Mais próximo de 0 o programa será mais LFU, mais próximo de 1 será mais LRU. Em 0 será 100% LFU e em 2 será MUITO LRU

const int custoC1 = 10;
const int custoC2 = 100;
const int custoC3 = 1000;
const int custoRAM = 10000;
const int custoHD = 100000;



BlocoMemoria buscarNasMemorias(CPU *cpu,Endereco e, RAM* ram, BlocoMemoria* cache1, BlocoMemoria* cache2, BlocoMemoria* cache3, int tamCache1, int tamCache2, int tamCache3){
    int custo = 0;
    
    //buscar na cache1
    int posInicial = e.endBloco % 4;
    custo+=custoC1;
    for(int i = posInicial; i < tamCache1;i += 4){
        int tempoDesatualizado = cpu->PC - cache1[i].UltimoAcesso;
        cache1[i].crf *= pow(0.5, tempoDesatualizado*LAMBDA);//penaliza o envelhecimento
        if(e.endBloco == cache1[i].endBloco){
            cache1[i].cacheHit = 1;
            cache1[i].custo = custo;
            cache1[i].crf += 1;//incrementa o contador de frequencia recenciado
            cache1[i].UltimoAcesso = cpu->PC;//atualiza o tempo do ultimo acesso
            for(int j = i + 4; j < tamCache1; j+=4){//envelhece os blocos da cache1 para implementar o envelhecimento
                int tempoDesatualizado = cpu->PC - cache1[j].UltimoAcesso;
                cache1[j].crf *= pow(0.5, tempoDesatualizado*LAMBDA);
            }
            return cache1[i];
        }
    }

    //valor mais antigo e menos frequente a ser acessado da cache 1:
    int antigoC1 = posInicial;

    for (int i = posInicial; i < tamCache1; i += 4) {
        // procura qual é o mais velho e menos frequente
        if(cache1[i].crf < cache1[antigoC1].crf)
            antigoC1 = i;
    }

    int posicaoC1 = antigoC1;

    //buscar na cache2
    custo +=custoC2;
    for(int i = posInicial;i < tamCache2;i += 4){
        int tempoDesatualizado = cpu->PC - cache2[i].UltimoAcesso;
        cache2[i].crf *= pow(0.5, tempoDesatualizado*LAMBDA);//penaliza o envelhecimento
        if(e.endBloco == cache2[i].endBloco){
            cache2[i].cacheHit = 2;
            cache2[i].crf += 1;
            cache2[i].UltimoAcesso = cpu->PC;
            for(int j = i + 4; j < tamCache2; j+=4){//envelhece os blocos da cache2 para implementar o envelhecimento
                int tempoDesatualizado = cpu->PC - cache2[j].UltimoAcesso;
                cache2[j].crf *= pow(0.5, tempoDesatualizado*LAMBDA);
            }
            int posicaoC2 = i;//so para ficar mais legivel abaixo 
            return movCache2Cache1(posicaoC1,posicaoC2,cache1,cache2,custo);
        }
    }


    //valor mais antigo e menos frequente a ser acessado da cache 2:
    int antigoC2 = posInicial;

    for (int i = posInicial; i < tamCache2; i += 4) {
        // procura qual é o mais velho e menos frequente
        if(cache2[i].crf < cache2[antigoC2].crf)
            antigoC2 = i;
    }

   int posicaoC2 = antigoC2;


    //buscar na cache3
    custo += custoC3;
    for(int i = posInicial; i < tamCache3; i+= 4){
        int tempoDesatualizado = cpu->PC - cache3[i].UltimoAcesso;
        cache3[i].crf *= pow(0.5, tempoDesatualizado*LAMBDA);
        if(e.endBloco == cache3[i].endBloco){
            cache3[i].cacheHit = 3;
            cache3[i].crf += 1;
            cache3[i].UltimoAcesso = cpu->PC;
            for(int j = i + 4; j < tamCache3; j+=4){//envelhece os blocos da cache3 para implementar o envelhecimento
                int tempoDesatualizado = cpu->PC - cache3[j].UltimoAcesso;
                cache3[j].crf *= pow(0.5, tempoDesatualizado*LAMBDA);
            }
            int posicaoC3 = i;//so para ficar mais legivel abaixo 
            return movCache3Cache1(posicaoC1,posicaoC2,posicaoC3,cache1,cache2,cache3,custo);
        }
    }

    //valor mais antigo e menos frequente a ser acessado da cache :
    int antigoC3 = posInicial;

    for (int i = posInicial; i < tamCache3; i += 4) {
        // procura qual é o mais velho e menos frequente
        if(cache3[i].crf < cache3[antigoC3].crf)
            antigoC3 = i;
    }

    int posicaoC3 = antigoC3;
    
    // buscar na RAM
    custo +=custoRAM;
    for(int i = posInicial; i < ram->tamanho; i+=4){
        int tempoDesatualizado = cpu->PC - ram->memoria[i].UltimoAcesso;
        ram->memoria[i].crf *= pow(0.5, tempoDesatualizado*LAMBDA);
        if(e.endBloco == ram->memoria[i].endBloco){
            ram->memoria[i].cacheHit = 4;
            ram->memoria[i].crf += 1;
            ram->memoria[i].UltimoAcesso = cpu->PC;
            for(int j = i + 4; j < ram->tamanho; j+=4){//envelhece os blocos da ram para implementar o envelhecimento
                int tempoDesatualizado = cpu->PC - ram->memoria[j].UltimoAcesso;
                ram->memoria[j].crf *= pow(0.5, tempoDesatualizado*LAMBDA);
            }
            int posicaoRam = i;//so para ficar mais legivel abaixo
            return movRamCache1(posicaoC1,posicaoC2,posicaoC3,posicaoRam,cache1,cache2,cache3,ram,e,cpu->PC,custo);
        }
    }

    int antigoRam = posInicial;

    for(int i = posInicial; i < ram->tamanho; i+=4){
        if(ram->memoria[i].crf < ram->memoria[antigoRam].crf)
            antigoRam = i;
    }

    int posicaoRam = antigoRam;

    custo += custoHD; // custo de acessar o HD caso não encontre na RAM
    return movHDCache1(posicaoC1,posicaoC2,posicaoC3,posicaoRam,cache1,cache2,cache3,ram,e,cpu->PC,custo);
}
void movEntreMemorias(int pos1,int pos2,BlocoMemoria *memoria1,BlocoMemoria *memoria2){
    BlocoMemoria aux = memoria1[pos1];
    memoria1[pos1] = memoria2[pos2];
    memoria2[pos2] = aux;
}


BlocoMemoria movCache2Cache1(int posicaoC1,int posicaoC2,BlocoMemoria* cache1,BlocoMemoria *cache2,int custo){

    movEntreMemorias(posicaoC1,posicaoC2,cache1,cache2);


    cache1[posicaoC1].custo = custo;
    cache1[posicaoC1].crf += 1;
    return cache1[posicaoC1];
}

BlocoMemoria movCache3Cache1(int posicaoC1,int posicaoC2, int posicaoC3, BlocoMemoria* cache1,BlocoMemoria *cache2,BlocoMemoria *cache3,int custo){

    //movendo da C3 para C2
    movEntreMemorias(posicaoC2,posicaoC3,cache2,cache3);


    //move da C2 para C1
    movEntreMemorias(posicaoC1,posicaoC2,cache1,cache2);


    cache1[posicaoC1].custo = custo;
    cache1[posicaoC1].crf += 1;//incrementa o contador de frequencia recenciado
    return cache1[posicaoC1];
}


BlocoMemoria movRamCache1(int posicaoC1,int posicaoC2,int posicaoC3,int posicaoRam, BlocoMemoria* cache1,BlocoMemoria *cache2,BlocoMemoria *cache3,RAM* ram, Endereco e, int PC,int custo){
    
    if(cache3[posicaoC3].atualizado){
        printf("Escrevendo bloco atualizado de volta na RAM: Bloco %d\n",cache3[posicaoC3].endBloco);
        cache3[posicaoC3].atualizado = false;
        cache3[posicaoC3].cacheHit = 0;
        movEntreMemorias(posicaoRam,posicaoC3,ram->memoria,cache3);
    }
    cache3[posicaoC3] = ram->memoria[posicaoRam];
    cache3[posicaoC3].crf = 1.0;
    cache3[posicaoC3].UltimoAcesso = PC;
    cache3[posicaoC3].cacheHit = 4;
 
    //movendo da C3 para C2
    movEntreMemorias(posicaoC2,posicaoC3,cache2,cache3);
 
    //move da C2 para C1
    movEntreMemorias(posicaoC1,posicaoC2,cache1,cache2);

    cache1[posicaoC1].custo = custo;
    cache1[posicaoC1].crf += 1;//incrementa o contador de frequencia recenciado
    return cache1[posicaoC1];
}

BlocoMemoria movHDCache1(int posicaoC1, int posicaoC2, int posicaoC3, int posicaoRam, BlocoMemoria* cache1, BlocoMemoria *cache2, BlocoMemoria *cache3, RAM* ram, Endereco e, int PC, int custo) {
    
    
    printf("Movendo Bloco %d da RAM para o HD e trazendo Bloco %d do HD\n", ram->memoria[posicaoRam].endBloco, e.endBloco);
    escreverHD(ram->memoria[posicaoRam].endBloco, ram->memoria[posicaoRam]);

    lerHD(e.endBloco, &ram->memoria[posicaoRam]);
    
    ram->memoria[posicaoRam].crf = 1.0;
    ram->memoria[posicaoRam].UltimoAcesso = PC;
    ram->memoria[posicaoRam].cacheHit = 5;
    ram->memoria[posicaoRam].atualizado = false;

    if(cache3[posicaoC3].atualizado) {
        printf("Atualizando RAM com Bloco %d vindo da C3\n", cache3[posicaoC3].endBloco);
        movEntreMemorias(posicaoRam,posicaoC3,ram->memoria,cache3);
    }
    else {
        printf("Movendo Bloco %d da RAM para a C3\n", ram->memoria[posicaoRam].endBloco);
        cache3[posicaoC3] = ram->memoria[posicaoRam];
    }

    movEntreMemorias(posicaoC2, posicaoC3, cache2, cache3);

    movEntreMemorias(posicaoC1, posicaoC2, cache1, cache2);

    cache1[posicaoC1].custo = custo;
    cache1[posicaoC1].crf += 1;

    return cache1[posicaoC1];
}