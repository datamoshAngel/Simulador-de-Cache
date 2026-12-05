#include <stdio.h>
#include <stdlib.h>
#include "funcoesTP3.h"

void programaAleatorioRepeticoes(CPU *cpu){
	cpu->programa = (Instrucao*)malloc(sizeof(Instrucao)*10001);

	int tempo = time(NULL);
	RAM* ram = (RAM*)malloc(sizeof(RAM));
	ram->tamanho = 1000;
	criarRAM_aleatoria(&ram->memoria,ram->tamanho);


	//lendo os arquivos

	FILE *arquivo = fopen("ProgramaPrincipalHDRep100FOR1.txt","r");
	int v[7],i=0;
	while(fscanf(arquivo,"%d:%d:%d:%d:%d:%d:%d",&v[0],&v[1],&v[2],&v[3],&v[4],&v[5],&v[6])== 7){
		//opcode
		cpu->programa[i].opcode = v[0];

		//add1
		cpu->programa[i].add1.endBloco=v[1];
		cpu->programa[i].add1.endPalavra= v[2]%4;

		//add2
		cpu->programa[i].add2.endBloco=v[3];
		cpu->programa[i].add2.endPalavra= v[4]%4;
		
		//add3
		cpu->programa[i].add3.endBloco=v[5];
		cpu->programa[i].add3.endPalavra= v[6]%4;

		i++;
	}

	fclose(arquivo);

	cpu->programa[10000].opcode = -1;
	
	criaHDAleatorio(2000);//gera um HD aleatorio para ser usado na RAM

	inicializar(cpu,8,16,32);

	iniciar(ram,cpu,8,16,32);
	free(cpu->programa);
	free(ram->memoria);
	free(ram);

	printf("\nTempo de execucao: %ld segundos\n", time(NULL) - tempo);
}


void programaTratadordeInterrupcoes(CPU *cpu, RAM *ram, int t1, int t2, int t3){//recebe a cpu por referência para poder acessar e modificar o estado da cpu principal, 
	//e a ram por referência para o tratador de interrupção poder acessar a mesma ram do programa principal
	//simula uma interrupção, onde o programa principal tem 10000 instruções e o tratador de interrupção tem 100 instruções. 
	//O tratador será chamado aleatoriamente durante a execução do programa principal, tendo uma chance de 1/100 a cada instrução.

	printf("Iniciando programa com tratador de interrupcao\n");

	Instrucao* programaInterrupcao = (Instrucao*)malloc(sizeof(Instrucao)*101);

	FILE *arquivo = fopen("ProgramaHDRep100IgualFOR1.txt","r");
	int v[7],i=0;
	while(fscanf(arquivo,"%d:%d:%d:%d:%d:%d:%d",&v[0],&v[1],&v[2],&v[3],&v[4],&v[5],&v[6])== 7){
		//opcode
		programaInterrupcao[i].opcode = v[0];

		//add1
		programaInterrupcao[i].add1.endBloco=v[1];
		programaInterrupcao[i].add1.endPalavra= v[2]%4;

		//add2
		programaInterrupcao[i].add2.endBloco=v[3];
		programaInterrupcao[i].add2.endPalavra= v[4]%4;
		
		//add3
		programaInterrupcao[i].add3.endBloco=v[5];
		programaInterrupcao[i].add3.endPalavra= v[6]%4;

		i++;
	}
	programaInterrupcao[100].opcode = -1;
	fclose(arquivo);

	cpu->programa = programaInterrupcao;
	iniciar(ram,cpu,t1,t2,t3);//ram sera passada por referencia para o tratador de interrupção poder acessar a mesma ram do programa principal

	free(programaInterrupcao);

	printf("\nPrograma com tratador de interrupcao finalizado!\n");
	printf("___________________________________________\n");
}
