#include "bloom.h" 
#include <stdlib.h>


Bloom* criarBloom(int m, int k){
  Bloom *b = malloc(sizeof(Bloom));

  if(b == NULL) return NULL;

  b->tamanhoBits = m;
  b->numeroHashes = k;
  
  int quantidadeBytes = (m + 7)/8;

  b->bits = calloc(quantidadeBytes,sizeof( unsigned char)); 
 
  if(b->bits == NULL) {
    free(b);
    return NULL;
  }
  return b;
}


void inserirBloom( Bloom *b, char *usuario){ 
  
  unsigned int h1 = hash1(usuario);
  unsigned int h2 = hash2(usuario);
  
  int indice;

  for(int i = 0; i<(b->numeroHashes);i++){ // se numeroHashes for 7 serao marcadas 7 posicoes diferentes no vetor de bits
  indice = (h1 + i * h2)%b->tamanhoBits; //Double Hashing
    setBit(b,indice);  
  }
  
}

int consultarBloom( Bloom *b, char *usuario){ 
  
  unsigned int h1 = hash1(usuario);
  unsigned int h2 = hash2(usuario);

  int indice;

  for(int i = 0; i<(b->numeroHashes);i++){  // se numeroHashes for 7 serao consultadas 7 posicoes diferentes no vetor de bits
  indice = (h1 + i * h2)%b->tamanhoBits; //Double Hashing
  if (getBit(b,indice) == 0) return 0;  //definitivamente nao existe
  }
  
  return 1; //possivelmente existe
}

unsigned int hash1(char *str){ //DJB2 
    
    unsigned int hash = 5381; //numero primo 

    int c;

    while ((c = *str++)){
      hash = hash * 33  + c; 
    }
  return hash;
  }

unsigned int hash2(char *str){ //SDBM

   unsigned int hash = 0;

   int c;

   while ((c = *str++)){
      hash = c + (hash * 65599);

   }
  return hash;
} 



void setBit(Bloom *b, int pos){ // ativa o bit

  if (pos < 0 || pos >= b->tamanhoBits) return; //verifica se pos esta dentro do limite 
    
  int byte = pos / 8; // em qual byte esta o bit 
  
  int bit = pos % 8; // posicao do bit dentro do byte

  b->bits[byte] |= (1 << bit); // ativa com 1 o bit especifico no byte correspondente
} 

int getBit(Bloom *b, int pos){ // consulta o bit
  
   if (pos < 0 || pos >= b->tamanhoBits) return 0;  //verifica se pos esta dentro do limite caso nao esteja ja retrona falso

   int byte = pos / 8;  // em qual byte esta o bit 

   int bit = pos % 8;  // em qual byte esta o bit 

   return (b->bits[byte] & (1<<bit)) != 0;  // retorna o valor da verificacao do bit especifico do byte correspondente caso esteja ativo 

}  
void liberarBloom(Bloom *b){
  if(b == NULL) return;
  free(b->bits);
  free(b);
}
