#pragma once

#include <Arduino.h>

static const char PAGINA_WEB[] PROGMEM = R"HTML(
<!DOCTYPE html>
<html lang="pt-BR">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>PlantGuard AS7263</title>
  <style>
    body {
      margin: 0;
      padding: 20px;
      font-family: Arial, sans-serif;
      background: #eef4ed;
      color: #18351c;
    }
    main {
      width: min(900px, 100%);
      margin: 0 auto;
    }
    h1 {
      margin: 0 0 6px;
      color: #1b5e20;
    }
    .grid {
      display: grid;
      grid-template-columns: repeat(2, minmax(0, 1fr));
      gap: 16px;
      margin-top: 18px;
    }
    .card {
      background: white;
      padding: 18px;
      border-radius: 14px;
      box-shadow: 0 4px 16px #18351c18;
    }
    .valor {
      font-size: 42px;
      font-weight: bold;
      color: #1b5e20;
      margin: 0;
    }
    .status {
      display: inline-block;
      padding: 8px 14px;
      border-radius: 999px;
      background: #eceff1;
      font-weight: bold;
    }
    .saudavel { color: #166534; background: #dcfce7; }
    .alerta { color: #854d0e; background: #fef9c3; }
    .estresse { color: #991b1b; background: #fee2e2; }
    .linha {
      display: flex;
      justify-content: space-between;
      border-bottom: 1px solid #e4ebe4;
      padding: 8px 0;
      gap: 12px;
    }
    table {
      width: 100%;
      border-collapse: collapse;
      margin-top: 10px;
    }
    th, td {
      padding: 10px;
      border-bottom: 1px solid #e4ebe4;
      text-align: left;
    }
    th {
      color: #526354;
      font-size: 13px;
      text-transform: uppercase;
    }
    footer {
      margin-top: 12px;
      text-align: right;
      color: #687969;
      font-size: 13px;
    }
    @media (max-width: 650px) {
      .grid { grid-template-columns: 1fr; }
    }
  </style>
</head>
<body>
  <main>
    <h1>PlantGuard NDVI</h1>
    <p>Leitura espectral com AS7263 e iluminação controlada</p>

    <section class="grid">
      <article class="card">
        <h2>Última medição</h2>
        <p class="valor" id="ndvi">0.00</p>
        <p>NDVI aproximado</p>
        <span class="status" id="status">Sem leitura</span>
        <p id="calibracao">Calibração pendente.</p>
      </article>

      <article class="card">
        <h2>Canais principais</h2>
        <div class="linha"><span>RED útil</span><strong id="red">0</strong></div>
        <div class="linha"><span>IR útil</span><strong id="ir">0</strong></div>
        <div class="linha"><span>RED normalizado</span><strong id="redNorm">0</strong></div>
        <div class="linha"><span>IR normalizado</span><strong id="irNorm">0</strong></div>
      </article>
    </section>

    <section class="grid">
      <article class="card">
        <h2>Diagnóstico óptico</h2>
        <div class="linha"><span>RED ambiente</span><strong id="ambRed">0</strong></div>
        <div class="linha"><span>RED bruto</span><strong id="brRed">0</strong></div>
        <div class="linha"><span>IR ambiente</span><strong id="ambIR">0</strong></div>
        <div class="linha"><span>IR bruto</span><strong id="brIR">0</strong></div>
      </article>

      <article class="card">
        <h2>Bandas AS7263</h2>
        <div class="linha"><span>610 nm</span><strong id="c610">0</strong></div>
        <div class="linha"><span>680 nm</span><strong id="c680">0</strong></div>
        <div class="linha"><span>730 nm</span><strong id="c730">0</strong></div>
        <div class="linha"><span>760 nm</span><strong id="c760">0</strong></div>
        <div class="linha"><span>810 nm</span><strong id="c810">0</strong></div>
        <div class="linha"><span>860 nm</span><strong id="c860">0</strong></div>
      </article>
    </section>

    <section class="card" style="margin-top:16px;">
      <h2>Histórico</h2>
      <table>
        <thead>
          <tr>
            <th>Data e hora</th>
            <th>NDVI</th>
            <th>Status</th>
          </tr>
        </thead>
        <tbody id="historico">
          <tr><td colspan="3">Nenhuma medição registrada.</td></tr>
        </tbody>
      </table>
    </section>

    <footer id="atualizacao">Conectando...</footer>
  </main>

  <script>
    function classeStatus(status) {
      const classes = {
        "Saudável": "saudavel",
        "Alerta": "alerta",
        "Estresse": "estresse"
      };
      return classes[status] || "";
    }

    function formatarData(timestamp) {
      if (!timestamp) return "Horário não sincronizado";
      return new Date(timestamp * 1000).toLocaleString("pt-BR");
    }

    async function sincronizarRelogio() {
      const epoch = Math.floor(Date.now() / 1000);
      await fetch("/sincronizar?epoch=" + epoch, { cache: "no-store" });
    }

    async function atualizar() {
      try {
        const [dadosResp, histResp] = await Promise.all([
          fetch("/dados", { cache: "no-store" }),
          fetch("/historico", { cache: "no-store" })
        ]);

        const d = await dadosResp.json();
        const h = await histResp.json();

        document.getElementById("ndvi").textContent = Number(d.ndvi).toFixed(2);
        document.getElementById("red").textContent = Number(d.red).toFixed(2);
        document.getElementById("ir").textContent = Number(d.ir).toFixed(2);
        document.getElementById("redNorm").textContent = Number(d.redNorm).toFixed(3);
        document.getElementById("irNorm").textContent = Number(d.irNorm).toFixed(3);

        document.getElementById("ambRed").textContent = Number(d.ambienteRed).toFixed(2);
        document.getElementById("brRed").textContent = Number(d.redBruto).toFixed(2);
        document.getElementById("ambIR").textContent = Number(d.ambienteIR).toFixed(2);
        document.getElementById("brIR").textContent = Number(d.irBruto).toFixed(2);

        document.getElementById("c610").textContent = Number(d.c610).toFixed(2);
        document.getElementById("c680").textContent = Number(d.c680).toFixed(2);
        document.getElementById("c730").textContent = Number(d.c730).toFixed(2);
        document.getElementById("c760").textContent = Number(d.c760).toFixed(2);
        document.getElementById("c810").textContent = Number(d.c810).toFixed(2);
        document.getElementById("c860").textContent = Number(d.c860).toFixed(2);

        const status = document.getElementById("status");
        status.textContent = d.status;
        status.className = "status " + classeStatus(d.status);

        document.getElementById("calibracao").textContent = d.calibrado
          ? `Calibrado — RED ref: ${Number(d.redBranco).toFixed(2)}, IR ref: ${Number(d.irBranco).toFixed(2)}`
          : "Calibração com papel branco pendente.";

        const tabela = document.getElementById("historico");
        if (h.length === 0) {
          tabela.innerHTML = '<tr><td colspan="3">Nenhuma medição registrada.</td></tr>';
        } else {
          tabela.innerHTML = h.map(item => `
            <tr>
              <td>${formatarData(item.timestamp)}</td>
              <td>${Number(item.ndvi).toFixed(2)}</td>
              <td><span class="status ${classeStatus(item.status)}">${item.status}</span></td>
            </tr>
          `).join("");
        }

        document.getElementById("atualizacao").textContent =
          "Atualizado em " + new Date().toLocaleTimeString("pt-BR");
      } catch (e) {
        document.getElementById("atualizacao").textContent =
          "Falha ao atualizar.";
      }
    }

    sincronizarRelogio().catch(() => {}).finally(atualizar);
    setInterval(atualizar, 2000);
  </script>
</body>
</html>
)HTML";
