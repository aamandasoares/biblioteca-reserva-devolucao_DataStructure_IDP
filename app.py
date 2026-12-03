from flask import Flask, jsonify, request, render_template
from datetime import datetime
import ctypes
import os

app = Flask(__name__)

_pasta = os.path.dirname(os.path.abspath(__file__))
_nome_lib = "libbiblioteca.dll" if os.name == "nt" else "libbiblioteca.so"
_lib_path = os.path.join(_pasta, _nome_lib)
if not os.path.exists(_lib_path):
    raise SystemExit(f"Arquivo {_nome_lib} não encontrado. Compile antes (veja o README).")
lib = ctypes.CDLL(_lib_path)


class Usuario(ctypes.Structure):
    _fields_ = [
        ("matricula", ctypes.c_int),
        ("nome",      ctypes.c_char * 40),
    ]


class Livro(ctypes.Structure):
    _fields_ = [
        ("codigo",           ctypes.c_int),
        ("titulo",           ctypes.c_char * 60),
        ("autor",            ctypes.c_char * 40),
        ("matricula_leitor", ctypes.c_int),
        ("nome_leitor",      ctypes.c_char * 40),
        ("espera",           ctypes.c_void_p),   # Fila* -> ponteiro opaco
    ]


# biblioteca.c
lib.cria_biblioteca.restype   = ctypes.c_void_p
lib.cria_biblioteca.argtypes  = []
lib.libera_biblioteca.restype  = None
lib.libera_biblioteca.argtypes = [ctypes.c_void_p]

lib.cadastrar_livro.restype  = ctypes.c_int
lib.cadastrar_livro.argtypes = [ctypes.c_void_p, ctypes.c_int, ctypes.c_char_p, ctypes.c_char_p]
lib.emprestar_livro.restype  = ctypes.c_int
lib.emprestar_livro.argtypes = [ctypes.c_void_p, ctypes.c_int, ctypes.c_int, ctypes.c_char_p]
lib.reservar_livro.restype   = ctypes.c_int
lib.reservar_livro.argtypes  = [ctypes.c_void_p, ctypes.c_int, ctypes.c_int, ctypes.c_char_p]
lib.devolver_livro.restype   = ctypes.c_int
lib.devolver_livro.argtypes  = [ctypes.c_void_p, ctypes.c_int, ctypes.POINTER(Usuario)]

lib.biblioteca_catalogo.restype    = ctypes.c_void_p
lib.biblioteca_catalogo.argtypes   = [ctypes.c_void_p]
lib.biblioteca_emprestados.restype  = ctypes.c_void_p
lib.biblioteca_emprestados.argtypes = [ctypes.c_void_p]

# lista.c
lib.tamanho_lista.restype      = ctypes.c_int
lib.tamanho_lista.argtypes     = [ctypes.c_void_p]
lib.consulta_lista_pos.restype  = ctypes.c_int
lib.consulta_lista_pos.argtypes = [ctypes.c_void_p, ctypes.c_int, ctypes.POINTER(Livro)]
lib.consulta_lista_cod.restype  = ctypes.c_int
lib.consulta_lista_cod.argtypes = [ctypes.c_void_p, ctypes.c_int, ctypes.POINTER(Livro)]

# fila.c
lib.tamanho_fila.restype       = ctypes.c_int
lib.tamanho_fila.argtypes      = [ctypes.c_void_p]
lib.consulta_fila_pos.restype  = ctypes.c_int
lib.consulta_fila_pos.argtypes = [ctypes.c_void_p, ctypes.c_int, ctypes.POINTER(Usuario)]


MENSAGENS_ERRO = {
    -1: "Falha de alocação de memória.",
    -2: "Já existe um livro com esse código.",
    -3: "Livro não encontrado.",
    -4: "Livro já está emprestado — faça uma reserva.",
    -5: "Livro está disponível na estante — faça o empréstimo direto.",
    -6: "Este usuário já está na fila de espera desse livro.",
    -7: "Este usuário já está com o livro em mãos.",
    -8: "Esse livro não está emprestado.",
}


_bib: int = lib.cria_biblioteca()
_log: list = []


def _txt(b: bytes) -> str:
    return b.decode("utf-8", errors="ignore")


def _enc(s: str, limite: int) -> bytes:
    # corta em bytes para caber no char[] do C sem quebrar acentos
    return s.strip().encode("utf-8")[: limite - 1].decode("utf-8", errors="ignore").encode("utf-8")


def _registrar(tipo: str, msg: str):
    _log.append({"hora": datetime.now().strftime("%H:%M:%S"), "tipo": tipo, "msg": msg})


def _ler_fila(fila_ptr) -> list:
    """Percorre a FILA em C (consulta_fila_pos) do início ao fim."""
    usuarios, pos, u = [], 1, Usuario()
    while lib.consulta_fila_pos(ctypes.c_void_p(fila_ptr), pos, ctypes.byref(u)):
        usuarios.append({"matricula": u.matricula, "nome": _txt(u.nome)})
        pos += 1
    return usuarios


def _ler_lista(lista_ptr) -> list:
    """Percorre a LISTA encadeada em C (consulta_lista_pos) do início ao fim."""
    livros, pos, lv = [], 1, Livro()
    while lib.consulta_lista_pos(ctypes.c_void_p(lista_ptr), pos, ctypes.byref(lv)):
        livros.append({
            "codigo": lv.codigo,
            "titulo": _txt(lv.titulo),
            "autor":  _txt(lv.autor),
            "leitor": {"matricula": lv.matricula_leitor, "nome": _txt(lv.nome_leitor)}
                      if lv.matricula_leitor else None,
            "espera": _ler_fila(lv.espera),
        })
        pos += 1
    return livros


def _estado():
    return {
        "catalogo":    _ler_lista(lib.biblioteca_catalogo(_bib)),
        "emprestados": _ler_lista(lib.biblioteca_emprestados(_bib)),
        "log":         _log[-60:],
    }


def _resposta(ok: bool, msg: str, status: int = 200):
    return jsonify(ok=ok, msg=msg, **_estado()), (status if ok else 400)


def _int(data, campo):
    try:
        v = int(data.get(campo))
        return v if v > 0 else None
    except (TypeError, ValueError):
        return None


def _popular_exemplo():
    exemplos = [
        (101, "Orgulho e Preconceito", "Jane Austen"),
        (102, "Dom Casmurro", "Machado de Assis"),
        (103, "Diário de um Banana: Dias de Cão", "Jeff Kinney"),
        (104, "Harry Potter e a Pedra Filosofal", "J. K. Rowling"),
        (105, "Amor e Gelato", "Jenna Evans Welch"),
    ]
    for cod, titulo, autor in exemplos:
        lib.cadastrar_livro(_bib, cod, _enc(titulo, 60), _enc(autor, 40))
    _registrar("info", f"Biblioteca criada com {len(exemplos)} livros de exemplo.")


_popular_exemplo()



@app.get("/")
def index():
    return render_template("index.html")


@app.get("/estado")
def estado():
    return jsonify(ok=True, **_estado())


@app.post("/cadastrar")
def cadastrar():
    d = request.get_json(force=True)
    cod, titulo, autor = _int(d, "codigo"), (d.get("titulo") or "").strip(), (d.get("autor") or "").strip()
    if not cod or not titulo or not autor:
        return _resposta(False, "Informe código (número positivo), título e autor.")
    r = lib.cadastrar_livro(_bib, cod, _enc(titulo, 60), _enc(autor, 40))
    if r != 1:
        return _resposta(False, MENSAGENS_ERRO.get(r, "Erro."))
    _registrar("cadastro", f"Livro #{cod} \"{titulo}\" inserido no catálogo.")
    return _resposta(True, f"Livro #{cod} cadastrado na estante.")


@app.post("/emprestar")
def emprestar():
    d = request.get_json(force=True)
    cod, mat, nome = _int(d, "codigo"), _int(d, "matricula"), (d.get("nome") or "").strip()
    if not cod or not mat or not nome:
        return _resposta(False, "Informe código do livro, matrícula e nome do usuário.")
    r = lib.emprestar_livro(_bib, cod, mat, _enc(nome, 40))
    if r != 1:
        return _resposta(False, MENSAGENS_ERRO.get(r, "Erro."))
    _registrar("emprestimo", f"Livro #{cod} removido do catálogo e emprestado para {nome} ({mat}).")
    return _resposta(True, f"Livro #{cod} emprestado para {nome}.")


@app.post("/reservar")
def reservar():
    d = request.get_json(force=True)
    cod, mat, nome = _int(d, "codigo"), _int(d, "matricula"), (d.get("nome") or "").strip()
    if not cod or not mat or not nome:
        return _resposta(False, "Informe código do livro, matrícula e nome do usuário.")
    r = lib.reservar_livro(_bib, cod, mat, _enc(nome, 40))
    if r <= 0:
        return _resposta(False, MENSAGENS_ERRO.get(r, "Erro."))
    _registrar("reserva", f"{nome} ({mat}) entrou na fila do livro #{cod} — posição {r}.")
    return _resposta(True, f"Reserva feita: {nome} é o {r}º da fila.")


@app.post("/devolver")
def devolver():
    d = request.get_json(force=True)
    cod = _int(d, "codigo")
    if not cod:
        return _resposta(False, "Informe o código do livro.")
    prox = Usuario()
    r = lib.devolver_livro(_bib, cod, ctypes.byref(prox))
    if r == 1:
        _registrar("devolucao", f"Livro #{cod} devolvido — fila vazia, voltou para o catálogo.")
        return _resposta(True, f"Livro #{cod} voltou para a estante.")
    if r == 2:
        nome = _txt(prox.nome)
        _registrar("devolucao", f"Livro #{cod} devolvido — desenfileirado {nome} ({prox.matricula}), que recebe o livro.")
        return _resposta(True, f"Livro #{cod} repassado para {nome}, 1º da fila.")
    return _resposta(False, MENSAGENS_ERRO.get(r, "Erro."))


@app.post("/consultar")
def consultar():
    d = request.get_json(force=True)
    cod = _int(d, "codigo")
    if not cod:
        return _resposta(False, "Informe o código do livro.")
    lv = Livro()
    if lib.consulta_lista_cod(lib.biblioteca_catalogo(_bib), cod, ctypes.byref(lv)):
        return _resposta(True, f"#{cod} \"{_txt(lv.titulo)}\" está DISPONÍVEL na estante.")
    if lib.consulta_lista_cod(lib.biblioteca_emprestados(_bib), cod, ctypes.byref(lv)):
        n = lib.tamanho_fila(ctypes.c_void_p(lv.espera))
        return _resposta(True, f"#{cod} \"{_txt(lv.titulo)}\" está EMPRESTADO para "
                               f"{_txt(lv.nome_leitor)} — {n} pessoa(s) na fila de espera.")
    return _resposta(False, "Livro não encontrado.")


@app.post("/reiniciar")
def reiniciar():
    global _bib, _log
    lib.libera_biblioteca(ctypes.c_void_p(_bib))   # libera listas, filas e nós
    _bib = lib.cria_biblioteca()
    _log = []
    _popular_exemplo()
    return _resposta(True, "Biblioteca reiniciada.")


if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000, debug=False)
