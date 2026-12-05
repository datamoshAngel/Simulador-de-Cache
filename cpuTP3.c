#include <stdio.h>
#include <stdlib.h>
#include "funcoesTP3.h"
#include <stdbool.h>
#include <math.h>
#include <time.h>

#define PROB_INTERRUPCAO 1 // 1% de chance de ocorrer uma interrupção a cada instrução

BlocoMemoria* iniciarCache(int tamanho){
	BlocoMemoria *umaCache = (BlocoMemoria*)malloc(sizeof(BlocoMemoria)*tamanho);
	for(int i =0; i < tamanho; i++){
		umaCache[i].endBloco = 0;
		umaCache[i].atualizado = false;
		umaCache[i].custo = 0;
		umaCache[i].cacheHit =0;
		umaCache[i].UltimoAcesso = 0;
		umaCache[i].crf = 0.0;
	}
	return umaCache;
}

void inicializar(CPU* cpu,int tamCache1,int tamCache2,int tamCache3){
	cpu->cache1 = iniciarCache(tamCache1);
	cpu->cache2 = iniciarCache(tamCache2);
	cpu->cache3 = iniciarCache(tamCache3);

	cpu->opcode = 0;
	cpu->PC = 0;
    cpu->missC1 = 0;
	cpu->hitC1 = 0;
	cpu->missC2 = 0;
	cpu->hitC2 = 0;
    cpu->missC3 = 0;
    cpu->hitC3 = 0;
	cpu->acessoRam = 0;
	cpu->acessoHD = 0;

	cpu->custo = 0;
}

void iniciar(RAM* ram, CPU* cpu,int tamCache1,int tamCache2,int tamCache3) {

	srand(time(NULL));

	cpu->opcode = 0;
	cpu->PC = 0;

	while(cpu->opcode != -1) {

		cpu->opcode = 0; // Reseta o opcode para evitar que uma instrução de interrupção anterior continue a afetar a execução do programa principal

		// Simula a chance de ocorrer uma interrupção
		if ((rand() % 100) < PROB_INTERRUPCAO && cpu->PC > 100) {//evita interrupção dentro de um programa de interrupção
			cpu->opcode = 2; // Opcode 2 para indicar uma interrupção
		}

		Instrucao* inst;

		if(cpu->opcode != 2) { // Se não for uma interrupção, executa a instrução normalmente
			inst = &cpu->programa[cpu->PC];
			cpu->opcode = inst->opcode;
		}

		//decodificar instrucao
			
		//executar instrucao
		//-1 -> halt
		// 0 -> soma
		// 1 -> subtrai
		
		
		if(cpu->opcode!=-1){
			
			cpu->registrador1 = buscarNasMemorias(cpu, inst->add1,ram,cpu->cache1,cpu->cache2,cpu->cache3, tamCache1, tamCache2, tamCache3);
			cpu->registrador2 = buscarNasMemorias(cpu, inst->add2,ram,cpu->cache1,cpu->cache2,cpu->cache3, tamCache1, tamCache2, tamCache3);
			cpu->registrador3 = buscarNasMemorias(cpu, inst->add3,ram,cpu->cache1,cpu->cache2,cpu->cache3, tamCache1, tamCache2, tamCache3);
			
			
			switch (cpu->registrador1.cacheHit){
				case 1:{
					cpu->hitC1++;
					break;
				}
				case 2:{
					cpu->missC1++;
					cpu->hitC2++;
					break;
				}
				case 3:{
					cpu->missC1++;
					cpu->missC2++;
					cpu->hitC3++;
					break;
				}
				case 4:{
					cpu->missC1++;
					cpu->missC2++;
					cpu->missC3++;
					cpu->acessoRam++;
					break;
				}
				case 5:{
					cpu->missC1++;
					cpu->missC2++;
					cpu->missC3++;
					cpu->acessoHD++;
					break;
				}
			}
					
			switch (cpu->registrador2.cacheHit){
				case 1:{
				cpu->hitC1++;
				break;
				}
				case 2:{
					cpu->missC1++;
					cpu->hitC2++;
					break;
				}
				case 3:{
					cpu->missC1++;
					cpu->missC2++;
					cpu->hitC3++;
					break;
				}
				case 4:{
					cpu->missC1++;
					cpu->missC2++;
					cpu->missC3++;
					cpu->acessoRam++;
					break;	
				}
				case 5:{
					cpu->missC1++;
					cpu->missC2++;
					cpu->missC3++;
					cpu->acessoHD++;
					break;
				}
			}
						
			switch (cpu->registrador3.cacheHit){
				case 1:{
					cpu->hitC1++;
					break;
				}
				case 2:{
					cpu->missC1++;
					cpu->hitC2++;
					break;
				}
				case 3:{
					cpu->missC1++;
					cpu->missC2++;
					cpu->hitC3++;
					break;
				}
				case 4:{
					cpu->missC1++;
					cpu->missC2++;
					cpu->missC3++;
					cpu->acessoRam++;
					break;
				}
				case 5:{
					cpu->missC1++;
					cpu->missC2++;
					cpu->missC3++;
					cpu->acessoHD++;
					break;
				}
			}
		}
	
		switch (cpu->opcode){
			case -1: {
				printf("PC = %d\n",cpu->PC);
				printf("Programa terminou!\n");

				printf("custo total: %d",cpu->custo);
				break;
			}
			case 0: {
				printf("PC = %d\n",cpu->PC);
				cpu->registrador3.palavras[inst->add3.endPalavra] = cpu->registrador1.palavras[inst->add1.endPalavra] + cpu->registrador2.palavras[inst->add2.endPalavra];
				int posC1 = inst->add3.endBloco % 4;//para percorrer a cache 1

				if(cpu->registrador3.cacheHit >= 1 && cpu->registrador3.cacheHit <= 4) {
					int posNaCache1 = -1;
        			for(int i = (inst->add3.endBloco % 4); i < tamCache1; i += 4) {
            			if(cpu->cache1[i].endBloco == inst->add3.endBloco) {
                			posNaCache1 = i;//percorre pra achar a posicao na cache 1
                			break;
            			}
        			}

        			if(posNaCache1 != -1) {
            			cpu->cache1[posNaCache1].atualizado = true;//marca como atualizado
            			cpu->cache1[posNaCache1].palavras[inst->add3.endPalavra] = cpu->registrador3.palavras[inst->add3.endPalavra];//atualiza o valor na cache 1
        			}
    			}

                cpu->custo += ((long long)cpu->registrador1.custo + (long long)cpu->registrador2.custo + (long long)cpu->registrador3.custo);

				printf("Inst sum -> RAM posicao %d com conteudo %d\n", inst->add3.endBloco, cpu->registrador3.palavras[inst->add3.endPalavra]);
                printf("Custo ate o momento: %d\n", cpu->custo);

                printf("Ate o momento: Hit C1: %d, Miss C1: %d\n", cpu->hitC1, cpu->missC1);
                printf("Ate o momento: Hit C2: %d, Miss C2: %d\n", cpu->hitC2, cpu->missC2);
                printf("Ate o momento: Hit C3: %d, Miss C3: %d\n", cpu->hitC3, cpu->missC3);
				printf("Ate o momento: Hit RAM: %d\n", cpu->acessoRam);
				printf("Ate o momento: Hit HD: %d\n", cpu->acessoHD);
				printf("------------------------------------------\n");
				break;
			}
			case 1: {
				printf("PC = %d\n",cpu->PC);
				cpu->registrador3.palavras[inst->add3.endPalavra] = cpu->registrador1.palavras[inst->add1.endPalavra] - cpu->registrador2.palavras[inst->add2.endPalavra];
                
				int posC1 = inst->add3.endBloco % 4;//para percorrer a cache 1

				if(cpu->registrador3.cacheHit >= 1 && cpu->registrador3.cacheHit <= 4) {//caso tenha sido um hit em alguma das memorias
					int posNaCache1 = -1;
        			for(int i = (inst->add3.endBloco % 4); i < tamCache1; i += 4) {
            			if(cpu->cache1[i].endBloco == inst->add3.endBloco) {
                			posNaCache1 = i;//percorre pra achar a posicao na cache 1
                			break;
            			}
        			}

        			if(posNaCache1 != -1) {
            			cpu->cache1[posNaCache1].atualizado = true;//marca como atualizado
            			cpu->cache1[posNaCache1].palavras[inst->add3.endPalavra] = cpu->registrador3.palavras[inst->add3.endPalavra];//atualiza o valor na cache 1
        			}
    			}

                cpu->custo += (cpu->registrador1.custo + cpu->registrador2.custo + cpu->registrador3.custo);

				printf("Inst sub -> RAM posicao %d com conteudo %d\n", inst->add3.endBloco, cpu->registrador3.palavras[inst->add3.endPalavra]);
                printf("Custo ate o momento: %d\n", cpu->custo);

                printf("Ate o momento: Hit C1: %d, Miss C1: %d\n", cpu->hitC1, cpu->missC1);
                printf("Ate o momento: Hit C2: %d, Miss C2: %d\n", cpu->hitC2, cpu->missC2);
                printf("Ate o momento: Hit C3: %d, Miss C3: %d\n", cpu->hitC3, cpu->missC3);
				printf("Ate o momento: Hit RAM: %d\n", cpu->acessoRam);
				printf("Ate o momento: Hit HD: %d\n", cpu->acessoHD);
				printf("___________________________________________\n");
				break;
			}
			case 2: {
				int pcAnterior = cpu->PC;
				Instrucao* programaAnterior = cpu->programa;
				programaTratadordeInterrupcoes(cpu, ram, tamCache1, tamCache2, tamCache3);//lida com a interrupção, funcionando como um programa normal, dentro do programa principal
				//a ram é passada por referência, então as alterações feitas na ram dentro do programa de interrupção vão refletir na ram principal
				cpu->PC = pcAnterior;//retorna o PC para a posição anterior à interrupção
				cpu->programa = programaAnterior;//retorna o programa para o programa principal
				cpu->opcode = 2;
				break;
			}
        }
		if(cpu->opcode != 2)
			(cpu->PC)++;
    }
}
