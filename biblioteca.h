//   catalogo    -> LISTA encadeada: livros disponíveis na estante
//                  (consulta rápida por código e remoção imediata no empréstimo)
//   emprestados -> LISTA encadeada: livros que estão com algum leitor
//   Livro.espera-> FILA: usuários que reservaram aquela obra (lista de espera)
#ifndef BIBLIOTECA_H
#define BIBLIOTECA_H

#include "lista.h"
#include "fila.h"

// Códigos de retorno
#define OK                     1
#define DEVOLVIDO_ESTANTE      1   // devolução: livro voltou para o catálogo
#define DEVOLVIDO_REPASSADO    2   // devolução: livro foi para o 1º da fila
#define ERRO_MEMORIA          -1
#define ERRO_CODIGO_EXISTE    -2
#define ERRO_NAO_ENCONTRADO   -3
#define ERRO_JA_EMPRESTADO    -4   // tentou emprestar um livro que não está na estante
#define ERRO_DISPONIVEL       -5   // tentou reservar um livro que está na estante
#define ERRO_JA_RESERVOU      -6   // usuário já está na fila desse livro
#define ERRO_JA_COM_USUARIO   -7   // usuário já está com o livro em mãos
#define ERRO_NAO_EMPRESTADO   -8   // tentou devolver um livro que está na estante

typedef struct Biblioteca {
    Lista *catalogo;
    Lista *emprestados;
} Biblioteca;

Biblioteca* cria_biblioteca();
void libera_biblioteca(Biblioteca* b);

int cadastrar_livro(Biblioteca* b, int codigo, const char* titulo, const char* autor);
int emprestar_livro(Biblioteca* b, int codigo, int matricula, const char* nome);
int reservar_livro(Biblioteca* b, int codigo, int matricula, const char* nome);
int devolver_livro(Biblioteca* b, int codigo, Usuario* proximo);

// Acesso às listas (usado pelo Python para exibir o estado)
Lista* biblioteca_catalogo(Biblioteca* b);
Lista* biblioteca_emprestados(Biblioteca* b);

#endif
