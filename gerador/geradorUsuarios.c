#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void gerar_string(char *str) {
    // Conjuntos de caracteres possiveis
    const char letras[] = "abcdefghijklmnopqrstuvwxyz";
    const char numeros[] = "0123456789";
    
    // Tamanhos dos conjuntos
    int tam_letras = sizeof(letras) - 1;
    int tam_numeros = sizeof(numeros) - 1;
    
    // Sorteia as 8 letras para as posicoes iniciais
    for (int i = 0; i < 8; i++) {
        str[i] = letras[rand() % tam_letras];
    }
    
    // Sorteia os 3 números para as posicoes finais
    for (int i = 8; i < 11; i++) {
        str[i] = numeros[rand() % tam_numeros];
    }
    
    // Adiciona o terminador de string nulo
    str[11] = '\0';
}

int main() {
    
    
    FILE *file = fopen("../data/usuarios1000.txt", "a");  // informa o nome e o local do arquivo 
	
	 // Inicializa o gerador de numeros aleatorios com o tempo atual
    srand(time(NULL));
    
    // String precisa ter espaco para 11 caracteres + o terminador '\0'

    char usuario[12];

    for(int i = 0; i <1000; i++){
     gerar_string(usuario);
	 fprintf(file,"%s\n",usuario);
		
	}
	
	printf("\nPrograma finalizado!");
	fclose(file);
  
    return 0;
}

