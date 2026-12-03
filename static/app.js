// app.js — interações da página (chama as rotas do Flask e desenha lista e filas)
const AJUDAS = {
  emprestar: "Remove o livro do catálogo (lista) e registra com quem ele está. Só funciona se o livro estiver na estante.",
  reservar:  "Insere o usuário no FIM da fila de espera do livro. Só para livros emprestados.",
  devolver:  "Se a fila estiver vazia, o livro volta ao catálogo. Senão, o 1º da fila é desenfileirado e recebe o livro.",
  consultar: "Busca o livro pelo código no catálogo e, se não estiver lá, nos emprestados.",
  cadastrar: "Cria o livro com uma fila de espera vazia e insere no catálogo em ordem de código.",
};
const BOTOES = {
  emprestar: ["Emprestar", "vermelho"], reservar: ["Reservar", "roxo"], devolver: ["Devolver", "verde"],
  consultar: ["Consultar", "azul"], cadastrar: ["Cadastrar livro", "azul"],
};
let opAtual = "emprestar";
const $ = id => document.getElementById(id);
const esc = s => String(s).replace(/[&<>"']/g, c => ({"&":"&amp;","<":"&lt;",">":"&gt;",'"':"&quot;","'":"&#39;"}[c]));

function trocarOp(op) {
  opAtual = op;
  document.querySelectorAll(".tab").forEach(t => t.classList.toggle("ativa", t.dataset.op === op));
  document.querySelectorAll(".campo").forEach(c => c.style.display = c.dataset.em.split(" ").includes(op) ? "" : "none");
  $("ajuda").textContent = AJUDAS[op];
  const [rot, cor] = BOTOES[op];
  $("btnEnviar").textContent = rot;
  $("btnEnviar").className = "btn " + cor;
}
document.querySelectorAll(".tab").forEach(t => t.addEventListener("click", () => trocarOp(t.dataset.op)));

function enviar(e) {
  e.preventDefault();
  const corpo = { codigo: $("codigo").value };
  if (opAtual === "cadastrar") { corpo.titulo = $("titulo").value; corpo.autor = $("autor").value; }
  if (opAtual === "emprestar" || opAtual === "reservar") { corpo.matricula = $("matricula").value; corpo.nome = $("nome").value; }
  chamar("/" + opAtual, corpo);
}

async function chamar(url, corpo) {
  try {
    const r = await fetch(url, { method: "POST", headers: { "Content-Type": "application/json" }, body: JSON.stringify(corpo) });
    const d = await r.json();
    mostrarAviso(d.ok, d.msg);
    if (d.catalogo) desenhar(d);
    if (d.ok && opAtual === "cadastrar") { $("titulo").value = ""; $("autor").value = ""; }
  } catch (err) { mostrarAviso(false, "Servidor indisponível."); }
}

function mostrarAviso(ok, msg) {
  const a = $("aviso");
  a.className = "aviso " + (ok ? "ok" : "erro");
  a.textContent = msg;
}

function escolherLivro(cod, op) {
  $("codigo").value = cod;
  if (op) trocarOp(op);
  $("codigo").focus();
}

function desenhar(d) {
  // Catálogo: inicio -> [no] -> [no] -> NULL
  const cat = $("catalogo");
  $("subCatalogo").textContent = `${d.catalogo.length} livro(s) na estante · inserção ordenada por código · remoção imediata no empréstimo`;
  let h = `<span class="ponteiro">*li (início)</span><span class="seta">→</span>`;
  d.catalogo.forEach(l => {
    h += `<div class="no" title="Clique para emprestar" onclick="escolherLivro(${l.codigo}, 'emprestar')">
            <div class="dado"><div class="cod">#${l.codigo}</div><div class="tit">${esc(l.titulo)}</div><div class="aut">${esc(l.autor)}</div></div>
            <div class="prox">prox</div></div><span class="seta">→</span>`;
  });
  h += `<span class="null">NULL</span>`;
  cat.innerHTML = h;

  // Emprestados com suas filas
  const emp = $("emprestados");
  if (!d.emprestados.length) {
    emp.innerHTML = `<p class="vazio">Nenhum livro emprestado no momento.</p>`;
  } else {
    emp.innerHTML = d.emprestados.map(l => {
      let fila = `<span class="rotulo">INÍCIO →</span>`;
      if (!l.espera.length) fila += `<span class="vazio" style="font-size:.78rem">fila vazia</span>`;
      l.espera.forEach((u, i) => {
        fila += `<div class="pessoa"><small>${i === 0 ? "próximo" : (i + 1) + "º"}</small>
                   <div class="chip">${u.matricula} · ${esc(u.nome)}</div></div>`;
      });
      fila += `<span class="rotulo">← FIM</span>`;
      return `<div class="emprestado">
        <div class="emp-topo">
          <div class="titulo"><span>#${l.codigo}</span>${esc(l.titulo)}</div>
          <div class="leitor">com <b>${esc(l.leitor.nome)}</b> (${l.leitor.matricula})</div>
        </div>
        <div class="fila">${fila}</div>
        <div class="emp-acoes">
          <button class="btn roxo" onclick="escolherLivro(${l.codigo}, 'reservar')">Reservar</button>
          <button class="btn verde" onclick="escolherLivro(${l.codigo}, 'devolver')">Devolver</button>
        </div></div>`;
    }).join("");
  }

  // Log
  const log = $("log");
  log.innerHTML = d.log.map(e => `<div><span class="h">${e.hora}</span><span class="${e.tipo}">${esc(e.msg)}</span></div>`).join("");
  log.scrollTop = log.scrollHeight;
}

trocarOp("emprestar");
fetch("/estado").then(r => r.json()).then(desenhar);
