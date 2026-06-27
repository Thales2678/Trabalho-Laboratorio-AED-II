#ifndef BLOOM_H
#define BLOOM_H


typedef struct{
  unsigned char *bits;
  int tamanhoBits;
  int numeroHashes; 
}Bloom;

Bloom* criarBloom(int m, int k); // criacao 

void inserirBloom( Bloom *b, char *usuario); //marcando os bits

int consultarBloom( Bloom *b, char *usuario); //busca

unsigned int hash1(char *str);

unsigned int hash2(char *str);

void setBit(Bloom *b, int pos); //ativa o bit

int getBit(Bloom *b, int pos); //consulta o bit

void liberarBloom(Bloom *b);


#endif