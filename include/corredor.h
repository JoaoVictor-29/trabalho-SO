#ifndef CORREDOR_H
#define CORREDOR_H

#include "robo.h"

#define CAPC_MAXIMA 3 // qtd maxima de robos dentro do corredor

typedef struct{
    int qtdDentroCorredor;
    Sentido sentidoAtual;
    int esperaA;
    int esperaB;
} Corredor;

#endif