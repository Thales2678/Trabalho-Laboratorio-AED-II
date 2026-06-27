#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include "../src/hash.h"
#include "../src/bloom.h"



typedef struct{
    
    long consultas;
    long consultasHash;
    long consultasEvitas;
    long falsos_positivos;
    double tempo_total;

}Metricas;


void menu();

void carregarArquivo(char *nomeArquivo, Hash *hash, Bloom *bloom); //carregar usuarios do arquivo

Metricas* inicializarMetricas();

double calcularTempoMedio(Metricas *m);

double taxaFalsosPositivos(Metricas *m);

void mostrarMetricas(Metricas *m, Hash *h, Bloom *b);

int main(int argc, char *argv[]){
    
    char arquivoTeste[50];

    char arquivoUsuario[50];

    strcpy(arquivoTeste,"./data/");
    
    strcat(arquivoTeste,argv[1]);

    strcpy(arquivoUsuario,"./data/");
    
    strcat(arquivoUsuario,argv[2]);
   
    int tamanho = atoi(argv[3]);

    int funcoesbloom = atoi(argv[4]);

    int tamBloom = atoi(argv[5]);
 
    Hash *h =  criarHash(tamanho);

    Bloom *b = criarBloom(tamBloom, funcoesbloom);

    Metricas *m = inicializarMetricas();
    
    clock_t start, end;
    
    carregarArquivo(arquivoUsuario,h,b);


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
    
            m->consultas++;
            start = clock();

        if(consultarBloom(b,buscaUser) == 1){
            
            m->consultasHash++;
            
            if(buscarHash (h,buscaUser) == 0 ) m->falsos_positivos++;    
                
             
        }else{
            m->consultasEvitas++;
        }
          end = clock();

          m->tempo_total += (double) (end - start);

    }
     
    fclose(file);

     m->tempo_total/CLOCKS_PER_SEC;
     mostrarMetricas(m,h,b);

     printf("\nFinalizando o programa...\n");

     liberarHash(h);
     liberarBloom(b);
     free(m);    

}



void carregarArquivo(char *nomeArquivo, Hash *hash, Bloom *bloom){

   
    //char arquivo[] = strcat("../data/",nomeArquivo);
   

   FILE *file = fopen(nomeArquivo, "r"); // abrindo aquivo em modo de leitura
   

   if(file==NULL){
		printf("Erro: Arquivo %s nao encontrado!\n", nomeArquivo);
		system("pause");
		exit(1);
	}


    char userName[12];

    while(fscanf(file, "%s", userName) != EOF){
        userName[strcspn(userName,"\n")] = '\0'; 
        inserirBloom(bloom, userName);
        inserirHash(hash, userName);
    }
    fclose(file);

}

Metricas* inicializarMetricas(){

    Metricas *m = malloc(sizeof(Metricas));

   if(m == NULL) return NULL;

    m->consultas = 0;
    m->consultasEvitas = 0;
    m->consultasHash = 0;
    m->falsos_positivos = 0;
    m->tempo_total = 0;

    return m;
}

double calcularTempoMedio(Metricas *m){
   
    return( m->tempo_total/ m->consultas);
 
}

double taxaFalsosPositivos(Metricas *m){
  
   return ((double) m->falsos_positivos/m->consultasHash)*100.0;

}
void mostrarMetricas(Metricas *m,Hash *h, Bloom *b){
    
     printf("\nTamanho da Hash: %d", h->tamanho);
     printf("\nTamanho Bloom: %d", b->tamanhoBits);
     printf("\nNúmero de funções Hash:%d",b->numeroHashes);
     printf("\nQuantidade de elementos armazenados na Hash:%d", h->quantidadeElementos);
     printf("\nQuantidade de consultas realizadas: %ld", m->consultas);
     printf("\nQuantidade de consultas na Hash:%ld", m->consultasHash);
     printf("\nConsultas evitadas pela Bloom: %ld" ,m->consultasEvitas);
     printf("\nNúmero de falsos positivos:%ld", m->falsos_positivos);  
     printf("\nTaxa percentual de falsos positivos: %f %%", taxaFalsosPositivos(m));
     printf("\nTempo médio das consulta: %lf", calcularTempoMedio(m));

}