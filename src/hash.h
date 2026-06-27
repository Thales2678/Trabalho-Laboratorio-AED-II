#ifndef HASH_H
#define HASH_H

typedef struct No{
  char usuario[12];
  struct No *prox;
} No;

typedef struct{
  No **tabela;
  int tamanho;
  int quantidadeElementos;
  int colisoes;
}Hash;

Hash* criarHash(int tamanho); //criar tabela 

unsigned int funcaoHash(char *str, int tamanho); // funcao hash

void inserirHash(Hash *h, char *usuario); //insercao 

int buscarHash(Hash *h, char *usuario); //busca 

void liberarHash(Hash *h); //limpar a tabela e liberar a memoria

#endif