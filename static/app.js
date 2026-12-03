// app.js — interações da página: chama as rotas do Flask e desenha estante, emprestados e filas
const AJUDAS = {
  emprestar: "Tira o livro da estante (remove da lista do catálogo) e registra com quem ele está.",
  reservar:  "Coloca o leitor no fim da lista de espera do livro. Só para livros emprestados.",
  devolver:  "Sem ninguém na espera, o livro volta à estante. Com espera, vai direto para o primeiro da fila.",
  consultar: "Procura o livro pelo código na estante e, se não estiver lá, nos emprestados.",
  cadastrar: "Inclui um livro novo no acervo, já com a lista de espera vazia.",
};
const BOTOES = {
  emprestar: "Emprestar", reservar: "Reservar", devolver: "Devolver",
  consultar: "Consultar", cadastrar: "Cadastrar livro",
};
// Qual trecho de código destacar no Modo aula para cada operação
const TRECHO_DA_OP = {
  emprestar: "remove_lista", reservar: "enfileira", devolver: "devolver_livro",
  consultar: "consulta_lista_cod", cadastrar: "insere_lista_ordenada",
};
const CORES_CAPA = ["#274f37", "#49010d", "#0a3756", "#965a38", "#97473c", "#8f9c70"];
const CORES_AV = ["#97473c", "#0a3756", "#8f9c70", "#965a38", "#cca49a", "#274f37"];

let opAtual = "emprestar";
let estado = { catalogo: [], emprestados: [], log: [] };
const $ = id => document.getElementById(id);
const esc = s => String(s).replace(/[&<>"']/g, c => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;" }[c]));

// ── Modo aula (liga/desliga a parte técnica) ─────────────────────────────────
function setAula(ligado) {
  document.body.classList.toggle("aula", ligado);
  $("btnAula").setAttribute("aria-pressed", ligado);
  try { localStorage.setItem("modoAula", ligado ? "1" : "0"); } catch (e) {}
}
$("btnAula").addEventListener("click", () => setAula(!document.body.classList.contains("aula")));
try { setAula(localStorage.getItem("modoAula") === "1"); } catch (e) { setAula(false); }

// ── Abas de operação ─────────────────────────────────────────────────────────
function trocarOp(op) {
  opAtual = op;
  document.querySelectorAll(".tab").forEach(t => t.classList.toggle("ativa", t.dataset.op === op));
  document.querySelectorAll(".campo").forEach(c => c.style.display = c.dataset.em.split(" ").includes(op) ? "" : "none");
  $("ajuda").textContent = AJUDAS[op];
  $("btnEnviar").textContent = BOTOES[op];
  $("btnEnviar").className = "btn " + op;
}
document.querySelectorAll(".tab").forEach(t => t.addEventListener("click", () => trocarOp(t.dataset.op)));

function enviar(e) {
  e.preventDefault();
  const corpo = { codigo: $("codigo").value };
  if (opAtual === "cadastrar") { corpo.titulo = $("titulo").value; corpo.autor = $("autor").value; }
  if (opAtual === "emprestar" || opAtual === "reservar") { corpo.matricula = $("matricula").value; corpo.nome = $("nome").value; }
  chamar("/" + opAtual, corpo, opAtual);
}

async function chamar(url, corpo, op) {
  try {
    const r = await fetch(url, { method: "POST", headers: { "Content-Type": "application/json" }, body: JSON.stringify(corpo) });
    const d = await r.json();
    mostrarAviso(d.ok, d.msg);
    if (d.catalogo) { estado = d; desenhar(); }
    if (d.ok && op === "cadastrar") { $("titulo").value = ""; $("autor").value = ""; }
    if (d.ok && op) destacarTrecho(TRECHO_DA_OP[op]);
  } catch (err) { mostrarAviso(false, "Servidor indisponível. A janela do servidor está aberta?"); }
}

function mostrarAviso(ok, msg) {
  $("aviso").className = "aviso " + (ok ? "ok" : "erro");
  $("aviso").textContent = msg;
}

function destacarTrecho(funcao) {
  document.querySelectorAll(".trecho").forEach(t => t.classList.toggle("destaque", t.id === "t-" + funcao));
}

// ── Escolher livro (clique na capa ou nos botões dos emprestados) ───────────
function escolher(cod, op) {
  $("codigo").value = cod;
  if (op) trocarOp(op);
  desenharSelecionado();
  document.querySelectorAll(".livro").forEach(l => l.classList.toggle("sel", +l.dataset.cod === cod));
  if (window.innerWidth < 920) $("selecionado").scrollIntoView({ behavior: "smooth", block: "center" });
}
$("codigo").addEventListener("input", desenharSelecionado);

function acharLivro(cod) {
  const a = estado.catalogo.find(l => l.codigo === cod);
  if (a) return { livro: a, livre: true };
  const b = estado.emprestados.find(l => l.codigo === cod);
  return b ? { livro: b, livre: false } : null;
}

function capaHTML(l) {
  if (l.capa) return `<div class="capa"><img src="${esc(l.capa)}" alt="Capa de ${esc(l.titulo)}" loading="lazy"></div>`;
  const cor = CORES_CAPA[l.codigo % CORES_CAPA.length];
  return `<div class="capa"><div class="gerada" style="background:${cor}"><b>${esc(l.titulo)}</b><small>${esc(l.autor)}</small></div></div>`;
}

function desenharSelecionado() {
  const achado = acharLivro(parseInt($("codigo").value, 10));
  if (!achado) { $("selecionado").innerHTML = `<div class="sel-vazio">Nenhum livro escolhido</div>`; return; }
  const l = achado.livro;
  $("selecionado").innerHTML = `<div class="mini">${capaHTML(l).replace('class="capa"', 'class="capa" style="width:42px"')}</div>
    <div><b>${esc(l.titulo)}</b><small>#${l.codigo} · ${esc(l.autor)}</small><br>
    <span class="estado ${achado.livre ? "livre" : "fora"}">${achado.livre ? "Na estante" : "Com " + esc(l.leitor.nome)}</span></div>`;
}

// ── Desenho ──────────────────────────────────────────────────────────────────
function iniciais(nome) {
  return nome.trim().split(/\s+/).slice(0, 2).map(p => p[0] || "").join("").toUpperCase();
}

function desenhar() {
  const d = estado;
  const naFila = d.emprestados.reduce((s, l) => s + l.espera.length, 0);
  $("nEstante").textContent = d.catalogo.length;
  $("nEmprestados").textContent = d.emprestados.length;
  $("nFila").textContent = naFila;
  const sel = parseInt($("codigo").value, 10);

  // Estante (capas)
  $("estante").innerHTML = d.catalogo.length
    ? d.catalogo.map(l => `<div class="livro${l.codigo === sel ? " sel" : ""}" data-cod="${l.codigo}" title="${esc(l.titulo)} — ${esc(l.autor)}" onclick="escolher(${l.codigo}, 'emprestar')">
        ${capaHTML(l)}<span class="cod">#${l.codigo}</span></div>`).join("")
    : `<div class="livro" style="width:auto;cursor:default"><p class="estante-vazia">A estante está vazia: todos os livros foram emprestados.</p></div>`;

  // Lista encadeada (Modo aula)
  let h = `<span class="ponteiro">*li</span><span class="seta">→</span>`;
  d.catalogo.forEach(l => { h += `<div class="no"><span class="d">#${l.codigo}</span><span class="p">prox</span></div><span class="seta">→</span>`; });
  $("cadeia").innerHTML = h + `<span class="null">NULL</span>`;

  // Emprestados e filas de espera
  $("emprestados").innerHTML = d.emprestados.length ? d.emprestados.map(l => {
    const fila = l.espera.length
      ? l.espera.map((u, i) => `<div class="pessoa"><div class="av" style="background:${CORES_AV[u.matricula % CORES_AV.length]}">${esc(iniciais(u.nome))}</div>
          <span class="nm">${esc(u.nome)}</span><span class="ps">${i === 0 ? "próximo" : (i + 1) + "º"}</span></div>`).join("")
      : `<span class="vazia">ninguém na espera</span>`;
    return `<article class="emp">
      ${capaHTML(l)}
      <div><h3>${esc(l.titulo)}</h3><p class="aut">${esc(l.autor)} · #${l.codigo}</p>
        <span class="com">com ${esc(l.leitor.nome)} · ${l.leitor.matricula}</span></div>
      <div class="espera"><p class="espera-tit">Lista de espera (${l.espera.length})</p>
        <div class="fila"><span class="ponta">INÍCIO →</span>${fila}<span class="ponta">← FIM</span></div></div>
      <div class="emp-acoes"><button class="r" onclick="escolher(${l.codigo}, 'reservar')">Reservar</button>
        <button class="d" onclick="escolher(${l.codigo}, 'devolver')">Devolver</button></div>
    </article>`;
  }).join("") : `<p class="sem-emp">Nenhum livro emprestado agora. Clique numa capa da estante para emprestar.</p>`;

  // Histórico
  $("log").innerHTML = d.log.slice().reverse().map(e =>
    `<div><span class="h">${e.hora}</span><span class="${e.tipo}">${esc(e.msg)}</span>${e.c ? `<span class="c">${esc(e.c)}</span>` : ""}</div>`).join("");

  desenharSelecionado();
}

trocarOp("emprestar");
fetch("/estado").then(r => r.json()).then(d => { estado = d; desenhar(); });
