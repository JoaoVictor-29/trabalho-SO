#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include "robo.h"

void criarRobo(Robo *robo, int id){
    robo ->id = id;
    robo -> sentido = rand() % 2; //o resultado vai ser 0 ou 1 por causa de A_B e B_A
    robo ->tempoChegada = 0;
    robo ->tempoTravessia = 0;
}

void finalizarRobo(){
    //encerre so a thread que chamou essa fubcao
    pthread_exit(NULL); 
}

//funcao aux
void *executarRobo(void *arg){
    Robo *robo = (Robo *)arg;//converte o ptr generico recebido para robo

    if(robo -> sentido == A_B)
        printf("Robo %d criado -- A -> B\n", robo->id);
    else
        printf("Robo %d criado -- B -> A\n", robo->id);

    finalizarRobo();
    return NULL;
}