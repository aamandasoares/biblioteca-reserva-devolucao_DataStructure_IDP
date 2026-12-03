#include "biblioteca.h"

static void le_texto(const char* msg, char* buf, int tam){
    printf("%s", msg);
    if(fgets(buf, tam, stdin) == NULL){ buf[0] = '\0'; return; }
    buf[strcspn(buf, "\n")] = '\0';
}

static int le_int(const char* msg){
    char buf[32];
    le_texto(msg, buf, sizeof(buf));
    return atoi(buf);
}

static void imprime_fila(Fila* fi){
    Usuario u;
    int pos = 1;
    if(fila_vazia(fi)){ printf("      fila de espera: (vazia)\n"); return; }
    printf("      fila de espera: INICIO -> ");
    while(consulta_fila_pos(fi, pos, &u)){
        printf("[%d %s] ", u.matricula, u.nome);
        pos++;
    }
    printf("<- FIM\n");
}

static void imprime_lista(Lista* li, int mostra_fila){
    Livro lv;
    int pos = 1;
    if(lista_vazia(li)){ printf("   (vazia)\n"); return; }
    while(consulta_lista_pos(li, pos, &lv)){
        printf("   #%d  %s — %s", lv.codigo, lv.titulo, lv.autor);
        if(lv.matricula_leitor > 0)
            printf("  | com: %d %s", lv.matricula_leitor, lv.nome_leitor);
        printf("\n");
        if(mostra_fila) imprime_fila(lv.espera);
        pos++;
    }
}

static void mostra_erro(int r){
    switch(r){
        case ERRO_MEMORIA:        printf("Erro: falha de alocação de memória.\n"); break;
        case ERRO_CODIGO_EXISTE:  printf("Erro: já existe livro com esse código.\n"); break;
        case ERRO_NAO_ENCONTRADO: printf("Erro: livro não encontrado.\n"); break;
        case ERRO_JA_EMPRESTADO:  printf("Livro emprestado. Faça uma reserva.\n"); break;
        case ERRO_DISPONIVEL:     printf("Livro está na estante. Faça o empréstimo direto.\n"); break;
        case ERRO_JA_RESERVOU:    printf("Usuário já está na fila desse livro.\n"); break;
        case ERRO_JA_COM_USUARIO: printf("Usuário já está com esse livro.\n"); break;
        case ERRO_NAO_EMPRESTADO: printf("Esse livro não está emprestado.\n"); break;
    }
}

int main(){
    Biblioteca* b = cria_biblioteca();
    if(b == NULL){ printf("Sem memória.\n"); return 1; }

    // Livros iniciais do acervo (outros podem ser incluídos pela opção 1 do menu)
    cadastrar_livro(b, 101, "Orgulho e Preconceito", "Jane Austen");
    cadastrar_livro(b, 102, "Dom Casmurro", "Machado de Assis");
    cadastrar_livro(b, 103, "Diário de um Banana: Dias de Cão", "Jeff Kinney");
    cadastrar_livro(b, 104, "Harry Potter e a Pedra Filosofal", "J. K. Rowling");
    cadastrar_livro(b, 105, "Amor e Gelato", "Jenna Evans Welch");

    int op;
    do {
        printf("\n===== BIBLIOTECA =====\n");
        printf("1 - Cadastrar livro\n2 - Emprestar livro\n3 - Reservar livro\n");
        printf("4 - Devolver livro\n5 - Consultar livro no catálogo\n");
        printf("6 - Listar catálogo (estante)\n7 - Listar emprestados e filas\n0 - Sair\n");
        op = le_int("Opção: ");

        int cod, mat, r;
        char titulo[60], autor[40], nome[40];
        Livro lv;
        Usuario u;

        switch(op){
        case 1:
            cod = le_int("Código: ");
            le_texto("Título: ", titulo, sizeof(titulo));
            le_texto("Autor: ", autor, sizeof(autor));
            r = cadastrar_livro(b, cod, titulo, autor);
            if(r == OK) printf("Livro cadastrado no catálogo.\n"); else mostra_erro(r);
            break;
        case 2:
            cod = le_int("Código do livro: ");
            mat = le_int("Matrícula do usuário: ");
            le_texto("Nome do usuário: ", nome, sizeof(nome));
            r = emprestar_livro(b, cod, mat, nome);
            if(r == OK) printf("Empréstimo feito. Livro removido da estante.\n"); else mostra_erro(r);
            break;
        case 3:
            cod = le_int("Código do livro: ");
            mat = le_int("Matrícula do usuário: ");
            le_texto("Nome do usuário: ", nome, sizeof(nome));
            r = reservar_livro(b, cod, mat, nome);
            if(r > 0) printf("Reserva feita. Posição na fila: %d\n", r); else mostra_erro(r);
            break;
        case 4:
            cod = le_int("Código do livro: ");
            r = devolver_livro(b, cod, &u);
            if(r == DEVOLVIDO_ESTANTE) printf("Livro devolvido à estante.\n");
            else if(r == DEVOLVIDO_REPASSADO)
                printf("Livro repassado para o 1º da fila: %d %s\n", u.matricula, u.nome);
            else mostra_erro(r);
            break;
        case 5:
            cod = le_int("Código: ");
            if(consulta_lista_cod(biblioteca_catalogo(b), cod, &lv))
                printf("Disponível: #%d %s — %s\n", lv.codigo, lv.titulo, lv.autor);
            else if(consulta_lista_cod(biblioteca_emprestados(b), cod, &lv))
                printf("Emprestado para %s (%d). %d pessoa(s) na fila.\n",
                       lv.nome_leitor, lv.matricula_leitor, tamanho_fila(lv.espera));
            else printf("Livro não encontrado.\n");
            break;
        case 6:
            printf("Catálogo (%d livro(s) na estante):\n", tamanho_lista(biblioteca_catalogo(b)));
            imprime_lista(biblioteca_catalogo(b), 0);
            break;
        case 7:
            printf("Emprestados (%d):\n", tamanho_lista(biblioteca_emprestados(b)));
            imprime_lista(biblioteca_emprestados(b), 1);
            break;
        }
    } while(op != 0);

    libera_biblioteca(b);
    return 0;
}
