
// catalogo gerL (livros disponíveis na estante)
// lista de livros emprestados (cada um com sua fila de reservas)
#ifndef LISTA_H
#define LISTA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fila.h"

// Dado armazenado na lista: o livro
typedef struct Livro {
    int  codigo;            // identificador único (chave de busca)
    char titulo[60];
    char autor[40];
    int  matricula_leitor;  // 0 = está na estante; >0 = quem está com o livro
    char nome_leitor[40];
    Fila *espera;           // FILA de usuários que reservaram esta obra
} Livro;

// Nó da lista (nos slides: "Elemento")
typedef struct ElementoLista {
    Livro dados;
    struct ElementoLista *prox;
} ElementoLista;

// Definição do tipo lista (igual ao slide: typedef Elemento* Lista;)
typedef ElementoLista* Lista;

Lista* cria_lista();
void   libera_lista(Lista* li);

int tamanho_lista(Lista* li);
int lista_vazia(Lista* li);

int insere_lista_ordenada(Lista* li, Livro lv);       // ordenada por código
int remove_lista(Lista* li, int codigo, Livro* removido);

int consulta_lista_cod(Lista* li, int codigo, Livro* lv);
int consulta_lista_pos(Lista* li, int pos, Livro* lv); // pos começa em 1

#endif
