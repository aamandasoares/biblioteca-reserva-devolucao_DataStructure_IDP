
#include "fila.h"

// CRIAR FILA: aloca o nó descritor com inicio e fim apontando para NULL
Fila* cria_fila(){
    Fila* fi = (Fila*) malloc(sizeof(Fila));
    if(fi != NULL){
        fi->fim = NULL;
        fi->inicio = NULL;
        fi->tamanho = 0;
    }
    return fi;
}

// LIBERAR FILA: percorre a fila liberando cada nó e, no fim, o descritor
void libera_fila(Fila* fi){
    if(fi != NULL){
        ElementoFila *aux;
        while(fi->inicio != NULL){
            aux = fi->inicio;
            fi->inicio = fi->inicio->prox;
            free(aux);
        }
        free(fi);
    }
}

// INSERÇÃO: final (ou em fila vazia)
int enfileira(Fila* fi, Usuario dados){
    if(fi == NULL) return 0;

    ElementoFila* novo_elemento = (ElementoFila*) malloc(sizeof(ElementoFila));
    if(novo_elemento == NULL) return 0;

    novo_elemento->dados = dados;
    novo_elemento->prox = NULL;

    if(fi->fim == NULL)                     // Fila vazia
        fi->inicio = novo_elemento;         // Primeiro elemento
    else
        fi->fim->prox = novo_elemento;      // Liga o antigo último ao novo
    fi->fim = novo_elemento;                // Atualiza o último elemento
    fi->tamanho++;

    return 1;
}

// REMOÇÃO: na fila a remoção é sempre no início; não se remove de fila vazia.
// O usuário removido é devolvido pelo ponteiro "removido" (passagem por referência).
int desenfileira(Fila* fi, Usuario* removido){
    if(fi == NULL || fi->inicio == NULL) return 0;

    ElementoFila *atual = fi->inicio;
    if(removido != NULL)
        *removido = atual->dados;

    fi->inicio = fi->inicio->prox;
    atual->prox = NULL;
    if(fi->inicio == NULL)                  // Fila ficou vazia
        fi->fim = NULL;

    free(atual);
    fi->tamanho--;
    return 1;
}

// ACESSAR o elemento do início da fila (sem remover)
int consulta_fila(Fila* fi, Usuario* u){
    if(fi == NULL || fi->inicio == NULL) return 0;
    *u = fi->inicio->dados;
    return 1;
}

int tamanho_fila(Fila* fi){
    if(fi == NULL) return 0;
    return fi->tamanho;
}

int fila_vazia(Fila* fi){
    if(fi == NULL) return 1;
    if(fi->inicio == NULL) return 1;
    return 0;
}

// Percorre a fila até a posição pedida (1 = início) — usado para exibir a fila
int consulta_fila_pos(Fila* fi, int pos, Usuario* u){
    if(fi == NULL || pos <= 0) return 0;
    ElementoFila *no = fi->inicio;
    int i = 1;
    while(no != NULL && i < pos){
        no = no->prox;
        i++;
    }
    if(no == NULL) return 0;
    *u = no->dados;
    return 1;
}

// Verifica se um usuário já está na fila (evita reserva duplicada)
int fila_contem(Fila* fi, int matricula){
    if(fi == NULL) return 0;
    ElementoFila *no = fi->inicio;
    while(no != NULL){
        if(no->dados.matricula == matricula) return 1;
        no = no->prox;
    }
    return 0;
}
