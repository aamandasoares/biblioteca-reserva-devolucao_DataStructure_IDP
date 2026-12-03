# biblioteca-reserva-devolucao_DataStructure_IDP
# 📚 Biblioteca — Reserva e Devolução

<p align="center">
	Sistema de gerenciamento de biblioteca com interface web em Python e estruturas de dados (lista encadeada e fila) em C.
</p>

<p align="center">
	<img src="https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white" alt="Linguagem C">
	<img src="https://img.shields.io/badge/Python-3776AB?style=for-the-badge&logo=python&logoColor=white" alt="Python">
	<img src="https://img.shields.io/badge/Flask-000000?style=for-the-badge&logo=flask&logoColor=white" alt="Flask">
</p>

Projeto desenvolvido para a Atividade Prática 2 de Estrutura de Dados do IDP, 2º semestre de 2026. As estruturas e regras do sistema são implementadas em C (seguindo os slides da disciplina) e usadas pelo Python por meio de `ctypes`, com uma interface web servida pelo Flask.

## ✨ Funcionalidades

- Cadastra livros no catálogo geral (estante), mantido em ordem de código.
- Consulta rápida de um livro pelo código.
- Empréstimo: remove o livro do catálogo na hora e registra com quem ele está.
- Reserva: o usuário entra no fim da lista de espera (fila) daquele livro.
- Devolução: se ninguém reservou, o livro volta para a estante; se há fila, o primeiro que reservou recebe o livro.
- Mostra os livros como capas numa estante e, para cada livro emprestado, quem está com ele e a lista de espera.
- **Modo aula** (botão no topo): mostra a lista encadeada desenhada (`*li → nó → ... → NULL`), os rótulos INÍCIO/FIM das filas, as funções em C chamadas em cada operação e o código das funções principais.

## 🧱 Estruturas de dados

| Necessidade | Estrutura | Arquivos |
|---|---|---|
| Catálogo geral de livros disponíveis (consulta rápida e remoção imediata no empréstimo) | Lista dinâmica encadeada (`Lista* li` = ponteiro para ponteiro), ordenada por código | `lista.h` / `lista.c` |
| Usuários que reservaram cada obra (lista de espera) | Fila dinâmica com nó descritor (`inicio`, `fim`, `tamanho`), uma por livro | `fila.h` / `fila.c` |
| Regras: cadastrar, emprestar, reservar, devolver | Usa as duas estruturas | `biblioteca.h` / `biblioteca.c` |

## 🧰 Tecnologias

- **C:** structs, ponteiros, alocação dinâmica, lista encadeada e fila.
- **Python:** integração com a biblioteca C por meio de `ctypes`.
- **Flask:** servidor web e rotas da aplicação.
- **HTML, CSS e JavaScript:** interface do sistema.

## 🚀 Como executar

### Pré-requisitos

- Python 3
- GCC (no Windows: MinGW-w64 / MSYS2 no PATH)
- Navegador web

### Windows (dois cliques)

- `rodar_web.bat` → compila `libbiblioteca.dll`, instala as dependências e abre http://localhost:5000
- `rodar_terminal.bat` → compila e abre o menu em C (sem Python)

### Linux / WSL / macOS

```bash
gcc -shared -fPIC -O2 biblioteca.c lista.c fila.c -o libbiblioteca.so
python3 -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt
python3 app.py
```

Abra [http://127.0.0.1:5000](http://127.0.0.1:5000) no navegador. Para parar o servidor, pressione `Ctrl+C` no terminal.

Versão só em C (terminal):

```bash
gcc main.c biblioteca.c lista.c fila.c -o biblioteca
./biblioteca
```

> A biblioteca (`.so` / `.dll`) precisa ser recompilada sempre que o código C for alterado.

## 🗂️ Estrutura do projeto

```text
.
├── app.py              # Aplicação Flask e integração com C (ctypes)
├── biblioteca.c        # Regras: cadastrar, emprestar, reservar, devolver
├── biblioteca.h        # Struct Biblioteca e códigos de retorno
├── lista.c             # Lista dinâmica encadeada (catálogo)
├── lista.h             # Struct Livro e declarações da lista
├── fila.c              # Fila dinâmica (lista de espera)
├── fila.h              # Struct Usuario e declarações da fila
├── main.c              # Menu no terminal (versão só em C)
├── requirements.txt    # Dependências Python
├── rodar_web.bat       # Windows: compila e abre a versão web
├── rodar_terminal.bat  # Windows: compila e abre a versão terminal
├── templates/
│   └── index.html      # Página do sistema
└── static/
    ├── app.css         # Estilos da interface
    ├── app.js          # Interações da página
    └── capas/          # Capas dos livros (101.jpg ... 105.jpg)
```

## 🎓 Conceitos praticados

Lista dinâmica encadeada, fila FIFO, estruturas (`struct`), ponteiros e ponteiro para ponteiro, alocação e liberação de memória (`malloc` / `free`) e integração entre C e Python.
