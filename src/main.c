#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include "hash.h"
#include "bloom.h"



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

void mostrarMetricas(Metricas *m, int quantidadeElementos);

int main(int argc, char *argv[]){

    
    char nomeArquivo[100];
     
    strcpy(nomeArquivo,"./data/");
    
    strcat(nomeArquivo,argv[1]);
    
    int tamanho = atoi(argv[2]);

    int funcoesbloom = atoi(argv[3]);

    int tamBloom = atoi(argv[4]);
    


    Hash *h =  criarHash(tamanho);

    Bloom *b = criarBloom(tamBloom, funcoesbloom);

    Metricas *m = inicializarMetricas();
    
    clock_t start, end;
    
    carregarArquivo(nomeArquivo,h,b);

  int op;
do{
        menu();
        scanf("%d", &op);
        getchar(); // Limpa o buffer do teclado (o '\n' deixado pelo scanf)

    switch(op) {
            case 1:

           printf("\nINSERIR ");
           char novoUser[12];
                fgets(novoUser, sizeof(novoUser), stdin);
                novoUser[strcspn(novoUser, "\n")] = '\0'; 
                
                inserirBloom(b,novoUser);
                inserirHash(h,novoUser);

            printf("\nUsuário inserido com sucesso!\n");

            break;

           case 2: 
                    char buscaUser[12];         
                    printf("CONSULTAR ");
                
                    fgets(buscaUser, sizeof(buscaUser), stdin);
                    buscaUser[strcspn(buscaUser, "\n")] = '\0'; 
        
                     m->consultas++;
                    start = clock();

                if(consultarBloom(b,buscaUser) == 1){
                    
                    printf("\nBloom:\nPossivelmente existe.\n");
                    m->consultasHash++;
                    
                    if(buscarHash (h,buscaUser) == 1 ){
                        
                        printf("\nHash: \nUsuário Encontrado\n");
                        
                    }else{
                        printf("\nHash:\nFalso Positivo detectado\n");
                        m->falsos_positivos++;    
                        
                        }
                        end = clock();
                        m->tempo_total += (double) (end - start);
            
                }else{
                    printf("\nBloom:\nUsuário inexistente\n");
                    m->consultasEvitas++;
                }
            
                break; 



            case 3:
            m->tempo_total =  m->tempo_total/CLOCKS_PER_SEC;
            mostrarMetricas(m,h->quantidadeElementos);
            break;
   
         case 4:
                printf("\nFinalizando o programa...\n");
                liberarHash(h);
                liberarBloom(b);
                free(m);
                break;
            
            
        default:
                printf("\nOpcao invalida!\n");
        }

}while(op != 4);


}


void menu(){
	printf("\n\n===========MENU============\n\n");
	printf("\n1 - Inserir Usuário\n");
	printf("\n2 - Buscar Usuario\n");
    printf("\n3 - Mostrar Estatísticas\n");
    printf("\n4 - Sair\n");
    printf("\n\n OPÇÃO: ");
}



void carregarArquivo(char *nomeArquivo, Hash *hash, Bloom *bloom){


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
   if(m->consultas != 0)
    return( m->tempo_total / m->consultas);
 else return 0;

}

double taxaFalsosPositivos(Metricas *m){
  if(m->consultasHash != 0){

   return ((double) m->falsos_positivos / m->consultasHash)*100.0;

  }else return 0.0;
}
void mostrarMetricas(Metricas *m, int quantidadeElementos){
    
     printf("\nQuantidade de usuários armazenados:%d", quantidadeElementos);
     printf("\nQuantidade de consultas: %ld", m->consultas);
     printf("\nConsultas evitadas pelo Bloom: %ld" ,m->consultasEvitas);
     printf("\nNúmero de falsos positivos:%ld", m->falsos_positivos);
     printf("\nTaxa de falsos positivos: %f", taxaFalsosPositivos(m));
     printf("\nTempo médio de consulta: %lf", calcularTempoMedio(m));

}