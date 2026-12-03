// fila.h — fila dinamica de reservas (lista de espera de UM livro)
// regra FIFO: quem reservou primeiro recebe o livro primeiro.
#ifndef FILA_H
#define FILA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Dado armazenado na fila: o usuário que reservou a obra
typedef struct Usuario {
    int  matricula;
    char nome[40];
} Usuario;


typedef struct ElementoFila {
    Usuario dados;
    struct ElementoFila *prox;
} ElementoFila;

// Nó descritor da fila
typedef struct Fila {
    ElementoFila *inicio;
    ElementoFila *fim;
    int tamanho;
} Fila;

Fila* cria_fila();
void  libera_fila(Fila* fi);

int enfileira(Fila* fi, Usuario dados);          // insere no FIM
int desenfileira(Fila* fi, Usuario* removido);   // remove do INÍCIO
int consulta_fila(Fila* fi, Usuario* u);         // acessa o INÍCIO

int tamanho_fila(Fila* fi);
int fila_vazia(Fila* fi);

// percorrem a fila sem remover
int consulta_fila_pos(Fila* fi, int pos, Usuario* u); // pos começa em 1
int fila_contem(Fila* fi, int matricula);

#endif
