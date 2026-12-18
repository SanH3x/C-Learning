"use strict";

/* ============================================================
   Data Processing API — Visualizador
   Consome os endpoints da própria API (mesma origem, sem CORS).
   ============================================================ */

const state = {
  datasets: [],
  selectedId: null,
  selected: null,
  pollTimer: null,
};

const $ = (seletor, raiz = document) => raiz.querySelector(seletor);

/* ---------- utilidades ---------- */

// Escapa texto que vem do CSV (nomes de colunas/datasets) antes de
// colocá-lo em HTML, evitando injeção de código.
function esc(valor) {
  return String(valor ?? "").replace(/[&<>"']/g, (c) => ({
    "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;",
  }[c]));
}

function fmt(n) {
  const num = Number(n);
  if (n === null || n === undefined || Number.isNaN(num)) return "—";
  return num.toLocaleString("pt-BR", { maximumFractionDigits: 2 });
}

const STATUS_TEXTO = {
  pending: "Pendente",
  running: "Executando",
  completed: "Concluído",
  failed: "Falhou",
};

function badge(status) {
  return `<span class="badge ${esc(status)}">${esc(STATUS_TEXTO[status] || status)}</span>`;
}

function toast(mensagem, tipo = "info") {
  const el = document.createElement("div");
  el.className = `toast ${tipo}`;
  el.textContent = mensagem;
  $("#toasts").appendChild(el);
  setTimeout(() => el.remove(), 4500);
}

// Chamada à API. Erros da API vêm como {"erro": "..."}; um 500 do Crow
// vem como texto simples, então o parse do JSON é tolerante.
async function api(caminho, opcoes) {
  const resposta = await fetch(caminho, opcoes);
  const texto = await resposta.text();

  let dados = null;
  try { dados = texto ? JSON.parse(texto) : null; } catch { /* corpo não é JSON */ }

  if (!resposta.ok) {
    const msg = dados && dados.erro
      ? dados.erro
      : `Falha na requisição (HTTP ${resposta.status})`;
    throw new Error(msg);
  }
  return dados;
}

/* ---------- saúde da API ---------- */

async function checkHealth() {
  const el = $("#health");
  const rotulo = el.querySelector("span");
  try {
    const r = await fetch("/api/health");
    const ok = r.ok && (await r.text()).trim() === "ok";
    el.className = `health ${ok ? "on" : "off"}`;
    rotulo.textContent = ok ? "API online" : "API com problema";
  } catch {
    el.className = "health off";
    rotulo.textContent = "API offline";
  }
}

/* ---------- datasets ---------- */

async function loadDatasets() {
  try {
    const dados = await api("/api/datasets");
    state.datasets = (dados && dados.datasets) || [];
    renderDatasets();
  } catch (e) {
    $("#dataset-list").innerHTML = `<li class="vazio">${esc(e.message)}</li>`;
  }
}

function renderDatasets() {
  const ul = $("#dataset-list");

  if (!state.datasets.length) {
    ul.innerHTML = `<li class="vazio">Nenhum dataset no banco de dados.</li>`;
    return;
  }

  ul.innerHTML = state.datasets.map((d) => `
    <li>
      <button type="button" class="item ${d.id === state.selectedId ? "ativo" : ""}" data-id="${d.id}">
        <strong>${esc(d.nome)}</strong>
        <small>#${d.id} · ${d.quantidade_linhas} linhas · ${d.quantidade_colunas} colunas</small>
      </button>
    </li>`).join("");
}

async function selectDataset(id) {
  clearInterval(state.pollTimer);

  state.selectedId = id;
  state.selected = state.datasets.find((d) => d.id === id) || null;
  renderDatasets();
  if (!state.selected) return;

  const d = state.selected;
  $("#empty-main").hidden = true;
  $("#main").hidden = false;
  $("#dataset-title").textContent = d.nome;
  $("#dataset-meta").textContent =
    `#${d.id} · ${d.quantidade_linhas} linhas · ${d.quantidade_colunas} colunas · enviado em ${d.criado_em}`;
  $("#btn-process").disabled = false;
  $("#job-box").hidden = true;

  preencherColunasFiltro();
  $("#f-val").value = "";

  await Promise.all([loadStats(), loadJobs(), loadRows()]);
}

function preencherColunasFiltro() {
  // a coluna id não serve de filtro estatístico
  const colunas = ((state.selected && state.selected.colunas) || [])
    .filter((c) => c.toLowerCase() !== "id");
  $("#f-col").innerHTML = colunas
    .map((c) => `<option value="${esc(c)}">${esc(c)}</option>`)
    .join("");
}

/* ---------- produtos (linhas do dataset) ---------- */

async function loadRows() {
  const id = state.selectedId;

  try {
    const dados = await api(`/api/datasets/${id}/rows`);
    if (id !== state.selectedId) return;

    $("#rows-head").innerHTML =
      `<tr>${dados.colunas.map((c) => `<th>${esc(c)}</th>`).join("")}</tr>`;
    $("#rows-body").innerHTML = dados.linhas
      .map((l) => `<tr>${l.map((v) => `<td>${esc(v)}</td>`).join("")}</tr>`)
      .join("");
  } catch (e) {
    toast(e.message, "erro");
  }
}

async function adicionarProduto(evento) {
  evento.preventDefault();
  if (!state.selectedId) return;

  try {
    await api(`/api/datasets/${state.selectedId}/rows`, {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify({
        produto: $("#p-nome").value,
        preco: $("#p-preco").value,
        quantidade: $("#p-qtd").value,
      }),
    });

    toast("Produto adicionado.", "ok");
    $("#produto-form").reset();

    await loadDatasets();                  // atualiza a contagem de linhas
    await selectDataset(state.selectedId); // recarrega tabela, estatísticas e histórico
    processDataset();                      // recalcula as estatísticas com o novo produto
  } catch (e) {
    toast(e.message, "erro");
  }
}

/* ---------- processamento (job) ---------- */

function showJob(job) {
  const box = $("#job-box");
  box.hidden = false;
  box.innerHTML =
    `<strong>Job #${esc(job.id)}</strong> ${badge(job.status)}` +
    (job.mensagem_erro ? ` <span class="erro-txt">${esc(job.mensagem_erro)}</span>` : "");
}

async function processDataset() {
  if (!state.selectedId) return;

  const botao = $("#btn-process");
  botao.disabled = true;

  try {
    const r = await api(`/api/datasets/${state.selectedId}/process`, { method: "POST" });
    toast(`Processamento iniciado (job #${r.job_id}).`, "ok");
    showJob({ id: r.job_id, status: "pending" });
    pollJob(r.job_id);
  } catch (e) {
    toast(e.message, "erro");
    botao.disabled = false;
  }
}

// Consulta o job a cada segundo até ele terminar (ou até 60 tentativas).
function pollJob(jobId) {
  clearInterval(state.pollTimer);
  let tentativas = 0;

  state.pollTimer = setInterval(async () => {
    tentativas += 1;

    try {
      const job = await api(`/api/jobs/${jobId}`);
      showJob(job);

      const terminou = job.status === "completed" || job.status === "failed";
      if (terminou || tentativas >= 60) {
        clearInterval(state.pollTimer);
        $("#btn-process").disabled = false;
        await loadJobs();

        if (job.status === "completed") {
          await loadStats();
          toast("Processamento concluído.", "ok");
        } else if (job.status === "failed") {
          toast(job.mensagem_erro || "O processamento falhou.", "erro");
        } else {
          toast("O job ainda não terminou. Atualize em instantes.", "erro");
        }
      }
    } catch (e) {
      clearInterval(state.pollTimer);
      $("#btn-process").disabled = false;
      toast(e.message, "erro");
    }
  }, 1000);
}

/* ---------- estatísticas ---------- */

async function loadStats(filtro = null) {
  const id = state.selectedId;
  let url = `/api/datasets/${id}/statistics`;

  if (filtro) {
    url += `?filter_column=${encodeURIComponent(filtro.coluna)}` +
           `&filter_op=${encodeURIComponent(filtro.op)}` +
           `&filter_value=${encodeURIComponent(filtro.valor)}`;
  }

  try {
    const dados = await api(url);
    if (id !== state.selectedId) return; // o usuário trocou de dataset no meio
    renderStats(dados);
  } catch (e) {
    if (id !== state.selectedId) return;
    renderStatsVazio(e.message);
  }
}

function renderStatsVazio(mensagem) {
  const vazio = $("#stats-empty");
  vazio.hidden = false;
  vazio.textContent = mensagem;
  $("#stats-grid").innerHTML = "";
  $("#cv-card").hidden = true;
}

function renderStats(dados) {
  // a coluna id não é uma medida: fica fora das estatísticas e da variabilidade
  const lista = (dados.estatisticas || []).filter((e) => e.coluna.toLowerCase() !== "id");
  const info = $("#filter-info");

  if (dados.filtro_aplicado) {
    info.hidden = false;
    info.textContent =
      `Filtro aplicado: ${dados.linhas_apos_filtro} linha(s) restante(s). ` +
      `As estatísticas foram recalculadas na hora.`;
  } else {
    info.hidden = true;
  }

  if (!lista.length) {
    renderStatsVazio("Nenhuma coluna numérica com valores neste recorte.");
    return;
  }

  $("#stats-empty").hidden = true;
  $("#stats-grid").innerHTML = lista.map(cartaoColuna).join("");

  $("#cv-card").hidden = false;
  $("#cv-bars").innerHTML = barrasVariabilidade(lista);
}

function cartaoColuna(e) {
  return `
    <article class="card coluna">
      <header>
        <h3>${esc(e.coluna)}</h3>
        <span class="pill">${esc(e.quantidade)} valores</span>
      </header>
      <dl class="metricas">
        <div><dt>Média</dt><dd>${fmt(e.media)}</dd></div>
        <div><dt>Mediana</dt><dd>${fmt(e.mediana)}</dd></div>
        <div><dt>Desvio padrão</dt><dd>${fmt(e.desvio_padrao)}</dd></div>
        <div><dt>Amplitude</dt><dd>${fmt(e.maximo - e.minimo)}</dd></div>
        <div><dt>Mínimo</dt><dd>${fmt(e.minimo)}</dd></div>
        <div><dt>Q1</dt><dd>${fmt(e.q1)}</dd></div>
        <div><dt>Q3</dt><dd>${fmt(e.q3)}</dd></div>
        <div><dt>Máximo</dt><dd>${fmt(e.maximo)}</dd></div>
      </dl>
      ${graficoCaixa(e)}
      <p class="legenda">Caixa: Q1 a Q3 · traço: mediana · ponto: média · linha: mínimo a máximo</p>
    </article>`;
}

/* ---------- gráficos ---------- */

// Gráfico de caixa (box plot) desenhado em SVG, na escala de cada coluna.
function graficoCaixa(e) {
  const largura = 400, altura = 74;
  const esquerda = 16, direita = 384;
  const faixa = (e.maximo - e.minimo) || 1; // evita divisão por zero se min == max
  const x = (v) => esquerda + ((v - e.minimo) / faixa) * (direita - esquerda);

  const yMeio = 30;
  const xq1 = x(e.q1);
  const larguraCaixa = Math.max(x(e.q3) - xq1, 2);

  return `
    <svg class="boxplot" viewBox="0 0 ${largura} ${altura}" role="img"
         aria-label="Distribuição de ${esc(e.coluna)}: mínimo ${fmt(e.minimo)}, mediana ${fmt(e.mediana)}, máximo ${fmt(e.maximo)}">
      <line class="bp-line" x1="${x(e.minimo)}" y1="${yMeio}" x2="${x(e.maximo)}" y2="${yMeio}"/>
      <line class="bp-line" x1="${x(e.minimo)}" y1="${yMeio - 9}" x2="${x(e.minimo)}" y2="${yMeio + 9}"/>
      <line class="bp-line" x1="${x(e.maximo)}" y1="${yMeio - 9}" x2="${x(e.maximo)}" y2="${yMeio + 9}"/>
      <rect class="bp-box" x="${xq1}" y="${yMeio - 14}" width="${larguraCaixa}" height="28" rx="3"/>
      <line class="bp-med" x1="${x(e.mediana)}" y1="${yMeio - 14}" x2="${x(e.mediana)}" y2="${yMeio + 14}"/>
      <circle class="bp-mean" cx="${x(e.media)}" cy="${yMeio}" r="4"/>
      <text class="bp-txt" x="${esquerda}" y="66" text-anchor="start">${fmt(e.minimo)}</text>
      <text class="bp-txt" x="${direita}" y="66" text-anchor="end">${fmt(e.maximo)}</text>
    </svg>`;
}

// Barras horizontais do coeficiente de variação (desvio padrão / média).
// É uma razão sem unidade, então colunas de escalas diferentes ficam comparáveis.
function barrasVariabilidade(lista) {
  const itens = lista.map((e) => ({
    nome: e.coluna,
    cv: e.media !== 0 ? e.desvio_padrao / Math.abs(e.media) : 0,
  }));
  const maior = Math.max(...itens.map((i) => i.cv), 0.0001);

  return itens.map((i) => `
    <div class="barra-linha">
      <span class="barra-rotulo" title="${esc(i.nome)}">${esc(i.nome)}</span>
      <div class="barra-trilho"><div class="barra" style="width:${((i.cv / maior) * 100).toFixed(1)}%"></div></div>
      <span class="barra-valor">${fmt(i.cv * 100)}%</span>
    </div>`).join("");
}

/* ---------- histórico ---------- */

async function loadJobs() {
  const id = state.selectedId;

  try {
    const dados = await api(`/api/datasets/${id}/jobs`);
    if (id !== state.selectedId) return;

    const jobs = (dados && dados.jobs) || [];
    $("#jobs-body").innerHTML = jobs.length
      ? jobs.map((j) => `
          <tr>
            <td>#${esc(j.id)}</td>
            <td>${badge(j.status)}</td>
            <td>${esc(j.criado_em)}</td>
            <td>${esc(j.finalizado_em ?? "—")}</td>
            <td>${esc(j.mensagem_erro ?? "")}</td>
          </tr>`).join("")
      : `<tr><td colspan="5" class="vazio">Nenhum processamento ainda.</td></tr>`;
  } catch (e) {
    toast(e.message, "erro");
  }
}

/* ---------- filtro ---------- */

function aplicarFiltro(evento) {
  evento.preventDefault();
  loadStats({
    coluna: $("#f-col").value,
    op: $("#f-op").value,
    valor: $("#f-val").value,
  });
}

function limparFiltro() {
  $("#f-val").value = "";
  loadStats();
}

/* ---------- inicialização ---------- */

document.addEventListener("DOMContentLoaded", () => {
  checkHealth();
  setInterval(checkHealth, 15000);
  // Os dados já estão no PostgreSQL: abre o dataset mais recente (a API lista do mais novo ao mais antigo).
  loadDatasets().then(() => {
    if (state.datasets.length) selectDataset(state.datasets[0].id);
  });

  $("#btn-reload-list").addEventListener("click", loadDatasets);

  $("#dataset-list").addEventListener("click", (ev) => {
    const botao = ev.target.closest("button[data-id]");
    if (botao) selectDataset(Number(botao.dataset.id));
  });

  $("#btn-process").addEventListener("click", processDataset);
  $("#btn-refresh").addEventListener("click", async () => {
    await loadDatasets();
    if (state.selectedId) await Promise.all([loadStats(), loadJobs(), loadRows()]);
  });

  $("#produto-form").addEventListener("submit", adicionarProduto);
  $("#filter-form").addEventListener("submit", aplicarFiltro);
  $("#btn-clear-filter").addEventListener("click", limparFiltro);
});
