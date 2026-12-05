#ifndef funcoesTP3_h
#define funcoesTP3_h
#include <stdbool.h>
#include <time.h>

/*----------------------------------------------------- */
//structs TP2

typedef struct endereco{
    int endBloco;
    int endPalavra;
} Endereco;

typedef struct blocoMemoria{
    int palavras[4];
    int endBloco;
    bool atualizado;
    int custo;
    int cacheHit;

    long int UltimoAcesso; // para implementar o LRU
    double crf; // contador de frequencia recenciado (LFU com envelhecimento)
    
} BlocoMemoria;

/*-----------------------------------------------------*/

typedef struct ram{
    BlocoMemoria* memoria;
    int tamanho;
} RAM;

typedef struct hd{
    BlocoMemoria* memoria;
    int tamanho;
} HD;

typedef struct instrucao{
    Endereco add1;
    Endereco add2;
    Endereco add3;
    int opcode;
} Instrucao;

typedef struct cpu{
    BlocoMemoria registrador1;
    BlocoMemoria registrador2;
    BlocoMemoria registrador3;
    int PC;
    int opcode;
    Instrucao* programa;

    int custo;
 
	//caches 1, 2 e 3 Hit e miss
	int missC1;
	int hitC1;
	int missC2;
	int hitC2;
    int missC3;
    int hitC3;
    int acessoRam;
    int acessoHD;
	
	BlocoMemoria* cache1;
	BlocoMemoria* cache2;
    BlocoMemoria* cache3;

} CPU;

typedef struct programas{
    CPU* cpu;
    RAM* ram;
} Programas;



BlocoMemoria* criarRAM(int tamanho);
void criarRAM_vazia(BlocoMemoria** memoria, int tamanho);
void criarRAM_aleatoria(BlocoMemoria** memoria, int tamanho);
void setDado (BlocoMemoria ** memoria, int endereco, BlocoMemoria conteudo);
BlocoMemoria getDado(BlocoMemoria *memoria, int endereco);
void imprimir(BlocoMemoria *memoria, int tamanho);
void imprimirBloco(BlocoMemoria bloco);

Instrucao* setPrograma(Instrucao* programaAux);

void inicializar(CPU* cpu,int tamCache1,int tamCache2,int tamCache3);
void iniciar(RAM* ram, CPU* cpu,int tamCache1,int tamCache2,int tamCache3);

void programaMult(CPU* cpu, int multiplicando, int multiplicador);
void programaDiv(CPU* cpu, int dividendo, int divisor);
void programaFat(CPU* cpu, int fat);
void programaRaiz(CPU* cpu,int valor);
void programaPot(CPU* cpu, int base, int expoente);
void programaFibonacci(CPU* cpu, int parcelas);
void programaSomaPA(CPU* cpu, int a1, int razao, int parcelas);
void programaSomaPG(CPU *cpu,int a,int r,int n);
void programaRaizes(CPU* cpu, int a, int b, int c);
void programaMDC(CPU *cpu, int a, int b);
void programaMMC(CPU *cpu, int a, int b);
void programaPitagoras(CPU *cpu,int x1,int y1,int x2, int y2);

void programaModulo(CPU *cpu,int valor);
void programaRetaCirculo(CPU *cpu, int xc, int yc, int raio, int a, int b, int c);
void programaVolumeEsfera(CPU *cpu, int raio);
void programaAreaEsfera(CPU *cpu, int raio);

/*-----------------------------------------------------*/

//funcoe TP2
BlocoMemoria* iniciarCache(int tamanho);

void programaAleatorioRepeticoes(CPU *cpu);
void programaTratadordeInterrupcoes(CPU *cpu, RAM *ram, int t1, int t2, int t3);
void programaAleatorio(CPU *cpu,int qdeInstrucoes, int tamanhoRam);

BlocoMemoria buscarNasMemorias(CPU *cpu,Endereco e, RAM* ram, BlocoMemoria* cache1, BlocoMemoria* cache2, BlocoMemoria* cache3, int tamCache1, int tamCache2, int tamCache3);

BlocoMemoria movCache2Cache1(int posicaoC1,int posicaoC2,BlocoMemoria* cache1,BlocoMemoria *cache2,int custo);

BlocoMemoria movCache3Cache1(int posicaoC1,int posicaoC2, int posicaoC3, BlocoMemoria* cache1,BlocoMemoria *cache2,BlocoMemoria *cache3,int custo);

BlocoMemoria movRamCache1(int posicaoC1,int posicaoC2,int posicaoC3,int posicaoRam,BlocoMemoria* cache1,BlocoMemoria *cache2,BlocoMemoria *cache3,RAM* ram, Endereco e, int custo, int PC);

BlocoMemoria movHDCache1(int posicaoC1,int posicaoC2,int posicaoC3,int posicaoRam, BlocoMemoria* cache1,BlocoMemoria *cache2,BlocoMemoria *cache3,RAM* ram, Endereco e, int PC,int custo);

void criaHDAleatorio(int tamanho);
void escreverHD(int endereco, BlocoMemoria conteudo);
void lerHD(int endereco, BlocoMemoria *conteudo);

#endif