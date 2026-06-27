#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include "../src/hash.h"




typedef struct{
    
    int consultas;
    int consultasFalhas;
    double tempo_encontradas;
    double tempo_falha;

}Metricas;


void carregarArquivo(char *nomeArquivo, Hash *hash); //carregar usuarios do arquivo

Metricas* inicializarMetricas();

void mostrarMetricas(Metricas *m, Hash *h);

int main(int argc, char *argv[]){

    char arquivoTeste[50];

    char arquivoUsuario[50];

    strcpy(arquivoTeste,"./data/");
    
    strcat(arquivoTeste,argv[1]);

    strcpy(arquivoUsuario,"./data/");
    
    strcat(arquivoUsuario,argv[2]);
    
    
    int tamanho = atoi(argv[3]);

    Hash *h =  criarHash(tamanho);

    Metricas *m = inicializarMetricas();
    
    clock_t start, end;
    
    carregarArquivo(arquivoUsuario,h);

  
     FILE *file = fopen(arquivoTeste, "r"); // abrindo aquivo em modo de leitura
   

   if(file==NULL){
		printf("Erro: Arquivo teste nao encontrado!\n");
		system("pause");
		exit(1);
	}

     char buscaUser[12];  
   
    int i;
    while(fscanf(file, "%s", buscaUser) != EOF){
        buscaUser[strcspn(buscaUser,"\n")] = '\0'; 
       
            start = clock();
            
            i = buscarHash (h,buscaUser);
           
            m->consultas++;
   
            if(i == 0){   
                m->consultasFalhas++;  
                
                end = clock();

                m->tempo_falha += (double) (end - start);
                
               
            }else{
                end = clock();
                m->tempo_encontradas += (double) (end - start);
               
        }
    }  

fclose(file);
           
      m->tempo_encontradas/CLOCKS_PER_SEC;
      m->tempo_falha/CLOCKS_PER_SEC;


       mostrarMetricas(m,h);

        printf("\nFinalizando o programa...\n");
        liberarHash(h);
        free(m);

}





void carregarArquivo(char *nomeArquivo, Hash *hash){

   
    // char arquivo[] = strcat("../data/",nomeArquivo);
   

   FILE *file = fopen(nomeArquivo, "r"); // abrindo aquivo em modo de leitura
   

   if(file==NULL){
		printf("Erro: Arquivo %s nao encontrado!\n", nomeArquivo);
		system("pause");
		exit(1);
	}


    char userName[12];

    while(fscanf(file, "%s", userName) != EOF){
        userName[strcspn(userName,"\n")] = '\0'; 
        inserirHash(hash, userName);
    }
    fclose(file);

}


Metricas* inicializarMetricas(){

    Metricas *m = malloc(sizeof(Metricas));

   if(m == NULL) return NULL;

    m->consultas = 0;
    m->consultasFalhas= 0;
    m->tempo_encontradas = 0;
    m->tempo_falha = 0;

    return m;
}



void mostrarMetricas(Metricas *m, Hash *h){

     printf("\nTamanho da Hash: %d", h->tamanho);
     printf("\nQuantidade de elementos armazenados:%d", h->quantidadeElementos);
     printf("\nQuantidade de consultas realizadas: %d", m->consultas);
     printf("\nQuantidades de consultas sem resultados a Hash: %d", m->consultasFalhas);    
     printf("\nTempo Medio de consulta: %f", (m->tempo_encontradas + m->tempo_falha)/ m->consultas);
     printf("\nTempo Medio de consulta sem resultados: %f", m->tempo_falha/m->consultasFalhas);
     printf("\nTempo Medio de consulta Uteis: %f", m->tempo_encontradas/(m->consultas - m->consultasFalhas));
    
}