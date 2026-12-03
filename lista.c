#include "lista.h"

Lista* cria_lista(){
    Lista* li = (Lista*) malloc(sizeof(Lista));
    if(li != NULL)
        *li = NULL;
    return li;
}


void libera_lista(Lista* li){
    if(li != NULL){
        ElementoLista* no;
        while((*li) != NULL){
            no = *li;
            *li = (*li)->prox;
            free(no);
        }
        free(li);
    }
}


int tamanho_lista(Lista* li){
    if(li == NULL)
        return 0;
    int cont = 0;
    ElementoLista* no = *li;
    while(no != NULL){
        cont++;
        no = no->prox;
    }
    return cont;
}


int lista_vazia(Lista* li){
    if(li == NULL)
        return 1;
    if(*li == NULL)
        return 1;
    return 0;
}

// INSERÇÃO ORDENADA (por código): cobre os 3 casos do slide
//   - lista vazia          -> no->prox = NULL; *li = no;
//   - início da lista      -> no->prox = (*li); *li = no;
//   - meio / final da lista -> percorre com "ant" e "atual" e encaixa o nó
int insere_lista_ordenada(Lista* li, Livro lv){
    if(li == NULL) return 0;

    ElementoLista* no = (ElementoLista*) malloc(sizeof(ElementoLista));
    if(no == NULL) return 0;
    no->dados = lv;

    if(lista_vazia(li)){                         // lista vazia
        no->prox = NULL;
        *li = no;
        return 1;
    }

    ElementoLista *ant = NULL, *atual = *li;
    while(atual != NULL && atual->dados.codigo < lv.codigo){
        ant = atual;
        atual = atual->prox;
    }
    if(atual == *li){                            // insere no início
        no->prox = (*li);
        *li = no;
    } else {                                     // insere no meio ou no final
        no->prox = atual;
        ant->prox = no;
    }
    return 1;
}

// REMOÇÃO por código: procura o nó, religa a lista e libera a memória.
// O livro removido é devolvido por referência (para ser usado no empréstimo).
int remove_lista(Lista* li, int codigo, Livro* removido){
    if(li == NULL || (*li) == NULL) return 0;

    ElementoLista *ant = NULL, *no = *li;
    while(no != NULL && no->dados.codigo != codigo){
        ant = no;
        no = no->prox;
    }
    if(no == NULL)                               // não encontrado
        return 0;

    if(removido != NULL)
        *removido = no->dados;

    if(no == *li)                                // remove o primeiro
        *li = no->prox;
    else                                         // remove do meio/final
        ant->prox = no->prox;

    free(no);
    return 1;
}

// CONSULTA por código (consulta rápida no catálogo)
int consulta_lista_cod(Lista* li, int codigo, Livro* lv){
    if(li == NULL) return 0;
    ElementoLista* no = *li;
    while(no != NULL && no->dados.codigo != codigo)
        no = no->prox;
    if(no == NULL)
        return 0;
    *lv = no->dados;
    return 1;
}

// CONSULTA por posição (1 = primeiro) — usada para exibir a lista inteira
int consulta_lista_pos(Lista* li, int pos, Livro* lv){
    if(li == NULL || pos <= 0) return 0;
    ElementoLista* no = *li;
    int i = 1;
    while(no != NULL && i < pos){
        no = no->prox;
        i++;
    }
    if(no == NULL)
        return 0;
    *lv = no->dados;
    return 1;
}
