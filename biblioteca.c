#include "biblioteca.h"

Biblioteca* cria_biblioteca(){
    Biblioteca* b = (Biblioteca*) malloc(sizeof(Biblioteca));
    if(b == NULL) return NULL;
    b->catalogo = cria_lista();
    b->emprestados = cria_lista();
    if(b->catalogo == NULL || b->emprestados == NULL){
        libera_lista(b->catalogo);
        libera_lista(b->emprestados);
        free(b);
        return NULL;
    }
    return b;
}

// Libera as filas de reserva de todos os livros de uma lista
static void libera_filas_da_lista(Lista* li){
    if(li == NULL) return;
    ElementoLista* no = *li;
    while(no != NULL){
        libera_fila(no->dados.espera);
        no->dados.espera = NULL;
        no = no->prox;
    }
}

void libera_biblioteca(Biblioteca* b){
    if(b == NULL) return;
    libera_filas_da_lista(b->catalogo);
    libera_filas_da_lista(b->emprestados);
    libera_lista(b->catalogo);
    libera_lista(b->emprestados);
    free(b);
}

// CADASTRO: cria o livro (com sua fila de espera vazia) e insere no catálogo
int cadastrar_livro(Biblioteca* b, int codigo, const char* titulo, const char* autor){
    if(b == NULL || codigo <= 0) return ERRO_NAO_ENCONTRADO;

    Livro aux;
    if(consulta_lista_cod(b->catalogo, codigo, &aux) ||
       consulta_lista_cod(b->emprestados, codigo, &aux))
        return ERRO_CODIGO_EXISTE;

    Livro lv;
    lv.codigo = codigo;
    strncpy(lv.titulo, titulo, sizeof(lv.titulo) - 1);
    lv.titulo[sizeof(lv.titulo) - 1] = '\0';
    strncpy(lv.autor, autor, sizeof(lv.autor) - 1);
    lv.autor[sizeof(lv.autor) - 1] = '\0';
    lv.matricula_leitor = 0;
    lv.nome_leitor[0] = '\0';
    lv.espera = cria_fila();
    if(lv.espera == NULL) return ERRO_MEMORIA;

    if(!insere_lista_ordenada(b->catalogo, lv)){
        libera_fila(lv.espera);
        return ERRO_MEMORIA;
    }
    return OK;
}

// EMPRÉSTIMO: remoção imediata do catálogo (estante) e inserção em emprestados
int emprestar_livro(Biblioteca* b, int codigo, int matricula, const char* nome){
    if(b == NULL) return ERRO_NAO_ENCONTRADO;

    Livro lv;
    if(!remove_lista(b->catalogo, codigo, &lv)){
        if(consulta_lista_cod(b->emprestados, codigo, &lv))
            return ERRO_JA_EMPRESTADO;          // está com alguém: só reservando
        return ERRO_NAO_ENCONTRADO;
    }

    lv.matricula_leitor = matricula;
    strncpy(lv.nome_leitor, nome, sizeof(lv.nome_leitor) - 1);
    lv.nome_leitor[sizeof(lv.nome_leitor) - 1] = '\0';
    if(!insere_lista_ordenada(b->emprestados, lv)){
        lv.matricula_leitor = 0;
        insere_lista_ordenada(b->catalogo, lv); // desfaz
        return ERRO_MEMORIA;
    }
    return OK;
}

// RESERVA: só faz sentido para livro emprestado -> entra no FIM da fila do livro.
// Retorna a posição do usuário na fila (1, 2, 3...) ou um código de erro.
int reservar_livro(Biblioteca* b, int codigo, int matricula, const char* nome){
    if(b == NULL) return ERRO_NAO_ENCONTRADO;

    Livro lv;
    if(!consulta_lista_cod(b->emprestados, codigo, &lv)){
        if(consulta_lista_cod(b->catalogo, codigo, &lv))
            return ERRO_DISPONIVEL;             // está na estante: pode emprestar direto
        return ERRO_NAO_ENCONTRADO;
    }
    if(lv.matricula_leitor == matricula)
        return ERRO_JA_COM_USUARIO;
    if(fila_contem(lv.espera, matricula))
        return ERRO_JA_RESERVOU;

    Usuario u;
    u.matricula = matricula;
    strncpy(u.nome, nome, sizeof(u.nome) - 1);
    u.nome[sizeof(u.nome) - 1] = '\0';

    // lv é uma cópia do livro, mas lv.espera aponta para a MESMA fila
    // guardada no nó da lista — por isso enfileirar aqui altera o livro real.
    if(!enfileira(lv.espera, u))
        return ERRO_MEMORIA;
    return tamanho_fila(lv.espera);
}

// DEVOLUÇÃO:
//   - fila de espera vazia     -> livro sai de emprestados e volta ao catálogo
//   - fila de espera com gente -> desenfileira o 1º e o livro passa direto para ele
int devolver_livro(Biblioteca* b, int codigo, Usuario* proximo){
    if(b == NULL) return ERRO_NAO_ENCONTRADO;

    Livro lv;
    if(!remove_lista(b->emprestados, codigo, &lv)){
        if(consulta_lista_cod(b->catalogo, codigo, &lv))
            return ERRO_NAO_EMPRESTADO;
        return ERRO_NAO_ENCONTRADO;
    }

    if(!fila_vazia(lv.espera)){
        Usuario u;
        desenfileira(lv.espera, &u);            // FIFO: primeiro que reservou
        lv.matricula_leitor = u.matricula;
        strcpy(lv.nome_leitor, u.nome);
        if(proximo != NULL) *proximo = u;
        if(!insere_lista_ordenada(b->emprestados, lv)) return ERRO_MEMORIA;
        return DEVOLVIDO_REPASSADO;
    }

    lv.matricula_leitor = 0;
    lv.nome_leitor[0] = '\0';
    if(!insere_lista_ordenada(b->catalogo, lv)) return ERRO_MEMORIA;
    return DEVOLVIDO_ESTANTE;
}

Lista* biblioteca_catalogo(Biblioteca* b){
    return (b == NULL) ? NULL : b->catalogo;
}

Lista* biblioteca_emprestados(Biblioteca* b){
    return (b == NULL) ? NULL : b->emprestados;
}
