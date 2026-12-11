#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "robo.h"    
#include "corredor.h" 
#include <pthread.h>

#define QTD_ROBOS 16
int main() {
    pthread_t threads[QTD_ROBOS]; //armazena os ids das threads
    Robo robos[QTD_ROBOS];//informacoes dos robos
    int threadsCriadas = 0;

    srand((unsigned int)time(NULL));

    printf("=========================================\n");
    printf("Sistema de controle do corredor\n");
    printf("=========================================\n");

    for(int i = 0; i < QTD_ROBOS; i++){
        criarRobo(&robos[i], i+1);
        //cria thread e passa endereco do robo 
        int retornoRobo = pthread_create(&threads[i], NULL, executarRobo, &robos[i]);

        if(retornoRobo != 0){
            printf("Erro ao criar thread");
            break;
        }
        threadsCriadas++;
    }

    for(int i = 0; i < threadsCriadas; i++){
        //esperando a finalizacao da thread
        int retornoRobo = pthread_join(threads[i], NULL);

        if(retornoRobo != 0){
            printf("Erro ao esperar thread");
            return EXIT_FAILURE;
        }
    }
    printf("\nThreads finalizadas: %d\n", threadsCriadas);
    return 0;
}