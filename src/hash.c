#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash.h"



Hash* criarHash(int tamanho){
    Hash *h = malloc(sizeof(Hash));
   
    if(h == NULL) return NULL;

    h->tamanho = tamanho;
    h->quantidadeElementos = 0;
    h->colisoes = 0;

    h->tabela =  malloc(tamanho * sizeof(No*));
    
    if(h->tabela == NULL){
      free(h);
      return NULL;
    }
    
    for(int i = 0; i < tamanho; i++)
        h->tabela[i] = NULL;

    return h;
}

void liberarHash(Hash *h){
  
  
  if(h == NULL) return;

 
   No *atual;
   No *temp;

  for(int i=0; i < h->tamanho;i++){
    atual = h->tabela[i];  
    
    while (atual != NULL)
    {
      temp = atual;

      atual = atual->prox;

      free(temp);
    }
  }
  free(h->tabela);
  free(h);
}
	


unsigned int funcaoHash(char *str, int tamanho){ // DJB2
    
    unsigned int hash = 0; 

    while (*str){
      hash = hash *31 + *str;
      str++;
    }
  return hash % tamanho;

}

void inserirHash(Hash *h, char *usuario){ //Insere no inicio da lista encadeada

    unsigned int indice;
    No *novo;

    indice = funcaoHash(usuario,h->tamanho);
    
    if(h->tabela[indice] !=NULL) //verifica se houve colisao
        h->colisoes++;    
   
   
    novo = malloc(sizeof(No));

    if(novo == NULL) return;

    strcpy(novo->usuario, usuario); 
    novo->prox = h->tabela[indice]; //insere no inicio da lista
    h->tabela[indice] = novo;
    h->quantidadeElementos++; 
  }
  
int buscarHash(Hash *h, char *usuario){ // pecorre a lista encadeada da posição calculada
 
  unsigned int indice;
  No *aux;

  indice = funcaoHash(usuario, h->tamanho);

  aux = h->tabela[indice];

  while(aux != NULL){
    if(strcmp(aux->usuario,usuario) == 0) 
       return 1; // usuario encontrado

    aux = aux->prox;
  }
  
  return 0; // ususario nao encontrado
}
 
