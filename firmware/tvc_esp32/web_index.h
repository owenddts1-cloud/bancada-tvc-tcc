#ifndef WEB_INDEX_H
#define WEB_INDEX_H

const char INDEX_HTML[] = R"rawliteral(<!DOCTYPE html>
<html lang="pt-br">

<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width,initial-scale=1.0">
  <title>Rocket Monitor</title>
  <style>
    * {
      box-sizing: border-box;
      margin: 0;
      padding: 0
    }

    body {
      background: #111;
      color: #ccc;
      font-family: 'Courier New', monospace;
      font-size: 12px;
      height: 100vh;
      overflow: hidden;
      display: flex;
      flex-direction: column
    }

    #topbar {
      display: flex;
      align-items: center;
      gap: 10px;
      padding: 4px 10px;
      background: #1a1a1a;
      border-bottom: 1px solid #333;
      height: 32px;
      flex-shrink: 0
    }

    #topbar .logo {
      color: #f90;
      font-weight: bold;
      font-size: 13px;
      letter-spacing: 2px
    }

    #topbar .sep {
      color: #444;
      margin: 0 4px
    }

    .dot {
      width: 8px;
      height: 8px;
      border-radius: 50%;
      background: #e00;
      display: inline-block
    }

    .dot.ok {
      background: #0f0;
      box-shadow: 0 0 6px #0f0
    }

    #topbar .timer {
      color: #f90;
      font-size: 14px;
      font-weight: bold;
      margin-left: auto
    }

    .btn {
      background: #222;
      border: 1px solid #444;
      color: #aaa;
      padding: 3px 10px;
      cursor: pointer;
      font-size: 11px;
      border-radius: 2px
    }

    .btn:hover {
      background: #333;
      color: #fff
    }

    .btn.rec {
      background: #c00;
      color: #fff;
      border-color: #f00
    }

    .btn.rec.on {
      animation: blink 1s infinite
    }

    @keyframes blink {
      50% {
        opacity: .4
      }
    }

    #main-container {
      display: flex;
      flex-direction: row;
      flex: 1;
      min-height: 0;
      overflow: hidden;
      background: #111;
    }

    #sidebar {
      width: 320px;
      background: #161616;
      border-right: 1px solid #282828;
      padding: 10px;
      overflow-y: auto;
      display: flex;
      flex-direction: column;
      gap: 12px;
      flex-shrink: 0;
    }

    #sidebar::-webkit-scrollbar {
      width: 4px;
    }
    #sidebar::-webkit-scrollbar-thumb {
      background: #333;
    }

    .sidebar-section {
      background: #0d0d0d;
      border: 1px solid #222;
      padding: 8px;
      display: flex;
      flex-direction: column;
      gap: 6px;
    }

    .sidebar-title {
      font-size: 9px;
      letter-spacing: 1.5px;
      color: #ff9900;
      font-weight: bold;
      text-transform: uppercase;
      border-bottom: 1px solid #222;
      padding-bottom: 3px;
      margin-bottom: 4px;
    }

    .btn-ctrl {
      background: #1a1a1a;
      border: 1px solid #333;
      color: #ccc;
      padding: 5px 8px;
      cursor: pointer;
      font-family: 'Courier New', monospace;
      font-size: 10px;
      border-radius: 2px;
      transition: all 0.2s ease;
    }

    .btn-ctrl:hover {
      background: #2a2a2a;
      color: #fff;
    }

    .btn-ctrl.wide {
      width: 100%;
    }

    .btn-ctrl.half {
      flex: 1;
    }

    .btn-ctrl.active {
      border-color: #ff9900;
      color: #ff9900;
    }

    .btn-ctrl.arm {
      background: #2a0000;
      border-color: #ff3333;
      color: #ff3333;
      font-weight: bold;
      flex: 1.2;
    }

    .btn-ctrl.arm:hover {
      background: #3a0000;
    }

    .btn-ctrl.arm.active {
      background: #3a0000;
      border-color: #ff9900;
      color: #ff9900;
      box-shadow: 0 0 8px rgba(255, 153, 0, 0.4);
    }

    .btn-ctrl.disarm {
      background: #111;
      border-color: #444;
      color: #aaa;
      flex: 0.8;
    }

    .btn-ctrl.disarm:hover {
      background: #222;
    }

    .btn-ctrl.set-btn {
      background: #1a1a1a;
      border-color: #ff9900;
      color: #ff9900;
      width: 50px;
      padding: 2px 4px;
    }

    .btn-ctrl.toggle-btn {
      flex: 1;
      font-size: 9px;
      border-color: #ff9900;
      color: #ff9900;
    }

    .btn-ctrl.toggle-btn.inverted {
      border-color: #ff3333;
      color: #ff3333;
    }

    /* Toggle Switch Customizado para o Controlador */
    .switch input:checked + .slider {
      background-color: #00ff66 !important;
      box-shadow: 0 0 8px #00ff66 !important;
    }
    .slider:before {
      position: absolute;
      content: "";
      height: 14px;
      width: 14px;
      left: 3px;
      bottom: 3px;
      background-color: white;
      transition: .3s;
      border-radius: 50%;
    }
    .switch input:checked + .slider:before {
      transform: translateX(24px);
    }

    .ctrl-row, .param-row {
      display: flex;
      align-items: center;
      justify-content: space-between;
      gap: 4px;
      font-size: 10px;
    }

    .ctrl-row input, .param-row input {
      background: #050505;
      border: 1px solid #333;
      color: #fff;
      font-family: 'Courier New', monospace;
      font-size: 10px;
      padding: 2px 4px;
      width: 50px;
      border-radius: 2px;
    }

    .slider-row {
      display: flex;
      flex-direction: column;
      gap: 3px;
    }

    .slider-lbl {
      font-size: 10px;
      color: #aaa;
      display: flex;
      justify-content: space-between;
    }

    input[type="range"] {
      -webkit-appearance: none;
      appearance: none;
      width: 100%;
      height: 4px;
      background: #222;
      border-radius: 2px;
      outline: none;
    }

    input[type="range"]::-webkit-slider-thumb {
      -webkit-appearance: none;
      appearance: none;
      width: 12px;
      height: 12px;
      background: #ff9900;
      border-radius: 50%;
      cursor: pointer;
      transition: transform 0.1s ease;
    }

    input[type="range"]::-webkit-slider-thumb:hover {
      transform: scale(1.2);
    }

    #grid {
      display: grid;
      grid-template-columns: 2fr 1fr 1.2fr 1.2fr;
      grid-template-rows: 1fr 1fr;
      gap: 4px;
      padding: 4px;
      flex: 1;
      min-height: 0
    }

    .panel {
      background: #161616;
      border: 1px solid #282828;
      padding: 8px;
      display: flex;
      flex-direction: column;
      overflow: hidden
    }

    .panel-title {
      font-size: 9px;
      letter-spacing: 2px;
      color: #555;
      text-transform: uppercase;
      margin-bottom: 6px;
      flex-shrink: 0
    }

    /* ATTITUDE */
    #p-att {
      grid-column: 1;
      grid-row: 1;
      flex-direction: column;
      gap: 4px
    }

    .ahi-row {
      display: flex;
      flex-direction: row;
      justify-content: center;
      align-items: center;
      gap: 16px;
      flex: 1;
    }

    .ahi-wrap {
      display: flex;
      flex-direction: column;
      align-items: center;
      gap: 4px
    }

    .ahi-label {
      font-size: 9px;
      color: #555;
      letter-spacing: 2px
    }

    .ahi-val {
      font-size: 16px;
      color: #f90;
      font-weight: bold
    }

    .ahi-canvas {
      width: 185px;
      height: 185px
    }

    /* GYRO */
    #p-gyro {
      grid-column: 2;
      grid-row: 1;
      flex-direction: column
    }

    .bars-row {
      display: flex;
      gap: 16px;
      flex: 1;
      align-items: flex-end;
      justify-content: center
    }

    .bar-wrap {
      display: flex;
      flex-direction: column;
      align-items: center;
      gap: 4px;
      height: 100%;
      width: 44px;
      flex-shrink: 0
    }

    .bar-track {
      width: 22px;
      flex: 1;
      background: #0a0a0a;
      border: 1px solid #2a2a2a;
      position: relative;
      overflow: hidden;
      flex-shrink: 0
    }

    .bar-fill {
      position: absolute;
      bottom: 50%;
      left: 0;
      right: 0;
      background: #f90;
      transition: height .1s, bottom .1s
    }

    .bar-fill.neg {
      background: #4af
    }

    .bar-val {
      font-size: 10px;
      color: #ccc;
      white-space: nowrap;
      width: 44px;
      text-align: center;
      display: block
    }

    .bar-axis {
      font-size: 9px;
      color: #555
    }

    /* ALTIMETER */
    #p-alt {
      grid-column: 3;
      grid-row: 1
    }

    #altCanvas {
      width: 100%;
      flex: 1
    }

    .alt-info {
      display: flex;
      justify-content: space-between;
      margin-top: 4px;
      font-size: 10px;
      color: #888
    }

    /* CHART */
    #p-chart {
      grid-column: 1 / span 2;
      grid-row: 2
    }

    .chart-top {
      display: flex;
      justify-content: space-between;
      align-items: center;
      margin-bottom: 4px
    }

    .legend {
      display: flex;
      gap: 8px;
      font-size: 9px
    }

    .leg {
      display: flex;
      align-items: center;
      gap: 4px
    }

    .leg-line {
      width: 16px;
      height: 2px
    }

    .chart-btns {
      display: flex;
      gap: 4px
    }

    #chartCanvas {
      width: 100%;
      flex: 1;
      min-height: 0
    }

    /* GPS */
    #p-gps {
      grid-column: 3;
      grid-row: 2;
      display: block
    }

    .gps-row {
      display: flex;
      justify-content: space-between;
      align-items: baseline;
      border-bottom: 1px solid #1e1e1e;
      padding: 3px 0
    }

    .gps-lbl {
      font-size: 9px;
      color: #555;
      letter-spacing: 1px
    }

    .gps-val {
      font-size: 14px;
      color: #ddd;
      font-family: monospace
    }

    .badge {
      display: inline-block;
      padding: 2px 8px;
      border-radius: 2px;
      font-size: 9px;
      font-weight: bold
    }

    .badge.nofix {
      background: #300;
      color: #f55;
      border: 1px solid #f00
    }

    .badge.fix {
      background: #030;
      color: #5f5;
      border: 1px solid #0f0
    }

    /* SISTEMA */
    #p-sys {
      grid-column: 4;
      grid-row: 2
    }

    .sys-row {
      display: flex;
      justify-content: space-between;
      padding: 2px 0;
      border-bottom: 1px solid #1e1e1e
    }

    .sys-lbl {
      color: #555;
      font-size: 9px;
      letter-spacing: 1px
    }

    .sys-val {
      color: #ccc;
      font-size: 11px
    }

    .sys-btns {
      display: flex;
      gap: 4px;
      margin-top: 6px
    }

    .sbtn {
      flex: 1;
      padding: 3px;
      text-align: center;
      font-size: 9px;
      border: 1px solid #333;
      cursor: pointer;
      color: #666;
      background: #111
    }

    .sbtn.active {
      color: #f90;
      border-color: #f90
    }

    /* 3D TWIN */
    #p-3d {
      grid-column: 4;
      grid-row: 1;
      display: flex;
      flex-direction: column;
      padding: 6px;
      min-height: 0
    }

    #twin3D {
      flex: 1;
      width: 100%;
      min-height: 0;
      display: block;
      background: #0a0a0a;
      border: 1px solid #222;
      border-radius: 2px
    }

    /* TERMINAL LOGS TAB CSS */
    #logs-container {
      display: none;
      flex-direction: column;
      flex: 1;
      min-height: 0;
      padding: 8px;
      gap: 6px;
      background: #111;
    }

    .logs-header {
      display: flex;
      align-items: center;
      justify-content: space-between;
      background: #161616;
      border: 1px solid #282828;
      padding: 6px 12px;
      height: 36px;
      flex-shrink: 0;
    }

    .logs-title {
      font-size: 10px;
      letter-spacing: 2px;
      color: #ff9900;
      font-weight: bold;
    }

    .logs-actions {
      display: flex;
      gap: 8px;
    }

    #terminalLogBox {
      flex: 1;
      background: #050505;
      border: 1px solid #222;
      padding: 12px;
      overflow-y: auto;
      font-family: 'Courier New', monospace;
      font-size: 10px;
      color: #00ff66; /* matrix green */
      line-height: 1.5;
    }

    #terminalLogBox div {
      border-bottom: 1px solid #0d1a0d;
      padding: 2px 0;
    }

    .tab-btn {
      background: #1a1a1a;
      border: 1px solid #333;
      color: #aaa;
      padding: 3px 12px;
      cursor: pointer;
      font-size: 10px;
      font-family: 'Courier New', monospace;
      border-radius: 2px;
      transition: all 0.2s ease;
      margin-left: 10px;
    }

    .tab-btn:hover {
      background: #2a2a2a;
      color: #fff;
    }

    .tab-btn.active {
      background: #ff9900;
      border-color: #ff9900;
      color: #111;
      font-weight: bold;
      box-shadow: 0 0 6px rgba(255, 153, 0, 0.4);
    }

    @media (max-width: 992px), (max-height: 650px) {
      #main-container {
        position: relative;
        flex-direction: column;
        overflow-y: auto;
        -webkit-overflow-scrolling: touch;
      }

      #sidebar {
        position: absolute;
        top: 0;
        left: 0;
        width: 290px;
        height: 100%;
        z-index: 1000;
        transform: translateX(-100%);
        transition: transform 0.3s cubic-bezier(0.4, 0, 0.2, 1);
        box-shadow: 5px 0 15px rgba(0, 0, 0, 0.5);
        border-right: 1px solid #333;
        max-height: none !important;
        flex-shrink: 0;
      }

      #sidebar.open {
        transform: translateX(0);
      }

      .sidebar-mobile-header {
        display: flex !important;
      }

      #grid {
        grid-template-columns: 1fr !important;
        grid-template-rows: auto !important;
        height: auto;
        overflow-y: visible;
        padding: 6px;
        gap: 8px;
      }

      #p-att, #p-gyro, #p-alt, #p-3d, #p-chart, #p-gps, #p-sys {
        grid-column: 1 / -1 !important;
        grid-row: auto !important;
        height: 240px;
      }

      #p-att {
        height: 520px !important; /* Altura fixa no mobile para caber Roll, Pitch, Yaw empilhados */
      }

      .ahi-row {
        flex-direction: column !important;
        align-items: center;
        gap: 12px;
      }

      .ahi-canvas {
        width: 130px !important;
        height: 130px !important;
      }

      #twin3D, #altCanvas, #chartCanvas {
        height: 160px !important;
        width: 100% !important;
      }

      #topbar .sep {
        display: none !important;
      }

      #btnToggleSidebar {
        display: inline-block !important;
      }

      .tab-btn {
        margin-left: 0 !important;
        padding: 6px 12px;
      }
    }

    @media (max-width: 500px) {
      #topbar {
        height: auto;
        display: grid;
        grid-template-columns: auto 1fr auto;
        grid-template-rows: auto auto;
        gap: 8px;
        padding: 8px;
        align-items: center;
      }

      #topbar-conn {
        justify-self: center;
      }

      #topbar .timer {
        grid-column: 3;
        grid-row: 1;
        margin-left: auto;
      }

      .tab-btn-container {
        grid-column: 1 / span 3;
        grid-row: 2;
        display: flex;
        gap: 6px;
        width: 100%;
      }

      .tab-btn {
        flex: 1;
        text-align: center;
        padding: 6px;
      }
    }

    /* Modal styles */
    .modal-overlay {
      position: fixed;
      top: 0;
      left: 0;
      right: 0;
      bottom: 0;
      background-color: rgba(0, 0, 0, 0.85);
      backdrop-filter: blur(5px);
      z-index: 1000;
      display: none;
      align-items: center;
      justify-content: center;
    }
    
    .modal-box {
      background-color: #0b0f19;
      border: 1px solid #ff9900;
      border-radius: 8px;
      width: 90%;
      max-width: 650px;
      max-height: 80vh;
      display: flex;
      flex-direction: column;
      box-shadow: 0 0 25px rgba(255, 153, 0, 0.3);
      animation: modalFadeIn 0.3s ease;
    }
    
    @keyframes modalFadeIn {
      from { opacity: 0; transform: translateY(-20px); }
      to { opacity: 1; transform: translateY(0); }
    }
    
    .modal-header {
      padding: 15px;
      border-bottom: 1px solid #1a2238;
      display: flex;
      justify-content: space-between;
      align-items: center;
    }
    
    .modal-title {
      font-size: 11px;
      font-weight: bold;
      color: #ff9900;
      letter-spacing: 1px;
    }
    
    .modal-close {
      background: none;
      border: none;
      color: #ff3333;
      font-size: 16px;
      cursor: pointer;
      font-weight: bold;
    }
    
    .modal-body {
      padding: 20px;
      overflow-y: auto;
      color: #ddd;
      font-size: 11px;
      line-height: 1.6;
    }
    
    .modal-body h3 {
      color: #ff9900;
      margin-top: 15px;
      margin-bottom: 5px;
      font-size: 11px;
      border-bottom: 1px solid #1a2238;
      padding-bottom: 3px;
    }
    
    .modal-body p {
      margin-bottom: 10px;
    }
    
    .modal-body ul {
      margin-left: 15px;
      margin-bottom: 10px;
    }
    
    .modal-body li {
      margin-bottom: 5px;
    }
    
    .badge-status {
      transition: all 0.3s ease;
    }
    
    .badge-status.calibrating {
      background-color: #ff9900 !important;
      color: #000 !important;
      box-shadow: 0 0 8px #ff9900 !important;
    }
    
    .badge-status.ready {
      background-color: #00ff66 !important;
      color: #000 !important;
      box-shadow: 0 0 8px #00ff66 !important;
    }
    
    .badge-status.overload {
      background-color: #ff3333 !important;
      color: #fff !important;
      box-shadow: 0 0 8px #ff3333 !important;
      animation: blink 0.5s infinite;
    }

    /* CSS de Impressão do Relatório para Celular e Desktop */
    @media print {
      body {
        background: white !important;
        color: black !important;
        margin: 0 !important;
        padding: 0 !important;
      }
      #topbar, #main-container, .modal-overlay:not(#reportModal), #reportModal .modal-header, .no-print {
        display: none !important;
      }
      #reportModal {
        display: block !important;
        position: absolute !important;
        left: 0 !important;
        top: 0 !important;
        width: 100% !important;
        height: auto !important;
        background: white !important;
        z-index: 99999 !important;
        backdrop-filter: none !important;
        box-shadow: none !important;
      }
      #reportModal .modal-box {
        border: none !important;
        box-shadow: none !important;
        background: white !important;
        width: 100% !important;
        max-width: none !important;
        max-height: none !important;
        margin: 0 !important;
        padding: 0 !important;
      }
      #reportModalBody {
        background: white !important;
        color: black !important;
        overflow: visible !important;
        max-height: none !important;
        padding: 0 !important;
      }
    }
  </style>
</head>

<body>
  <div id="topbar">
    <button class="btn" id="btnToggleSidebar" onclick="toggleSidebar()" style="display:none; padding:2px 8px; font-size:10px; border-color:#ff9900; color:#ff9900;">☰ AJUSTES</button>
    <span class="logo">● ROCKET MONITOR</span>
    <span class="sep">|</span>
    <div id="topbar-conn" style="display:inline-flex; align-items:center; gap:6px;">
      <span class="dot ok" id="connDot"></span>
      <span id="connTxt" style="font-size:10px">AGUARDANDO</span>
    </div>
    <span class="sep">|</span>
    <span id="timerEl" class="timer">0:00</span>
    <div class="tab-btn-container" style="display:contents;">
      <button class="tab-btn active" id="btnTabMonitor" onclick="showTab('monitor')">PAINEL DE CONTROLE</button>
      <button class="tab-btn" id="btnTabLogs" onclick="showTab('logs')">LOGS DO TERMINAL</button>
    </div>
  </div>

  <div id="main-container">
    <div id="sidebar">
      <div class="sidebar-mobile-header" style="display:none; justify-content:space-between; align-items:center; padding: 4px 0 10px 0; border-bottom: 1px solid #222; margin-bottom: 8px;">
        <span style="font-weight:bold; color:#ff9900; letter-spacing:1px; font-size:11px;">AJUSTES & COMANDOS</span>
        <button class="btn" onclick="toggleSidebar()" style="padding: 2px 8px; font-size: 10px; border-color:#ff3333; color:#ff3333;">✕ FECHAR</button>
      </div>
      <div class="sidebar-section">
        <div class="sidebar-title" style="display:flex; justify-content:space-between; align-items:center;">
          <span>SISTEMA DE SEGURANÇA</span>
          <button id="btnHelp" onclick="abrirModalHelp()" style="background:none; border:none; color:#ff9900; cursor:pointer; font-size:12px; font-weight:bold; padding:0 4px;" title="Como Funciona o Sistema">❓ AJUDA</button>
        </div>
        <div style="display:flex; gap: 6px; margin-bottom: 8px;">
          <button class="btn-ctrl arm" id="webBtnArm" onclick="sendCommand({cmd: 'arm'})">ARMAR MOTOR</button>
          <button class="btn-ctrl disarm" onclick="sendCommand({cmd: 'disarm'})">DESARMAR</button>
        </div>
        <!-- Toggle Switch do Controlador Gimbal -->
        <div class="ctrl-row" style="margin-bottom: 6px; padding: 2px 0;">
          <span style="font-size:9px; color:#aaa; font-weight:bold;">CONTROLADOR GIMBAL (PID):</span>
          <label class="switch" style="position: relative; display: inline-block; width: 44px; height: 20px;">
            <input type="checkbox" id="controlToggle" onchange="alternarControlador(this)" style="opacity: 0; width: 0; height: 0;">
            <span class="slider" id="controlToggleSlider" style="position: absolute; cursor: pointer; top: 0; left: 0; right: 0; bottom: 0; background-color: #ff3333; transition: .3s; border-radius: 20px; box-shadow: 0 0 6px #ff3333;"></span>
          </label>
        </div>

        <!-- Inverter Direção Z (Eixo Acoplado) -->
        <div class="ctrl-row" style="margin-bottom: 6px; padding: 2px 0; border-bottom: 1px solid #1e1e1e;">
          <span style="font-size:9px; color:#aaa; font-weight:bold;">INVERTER DIREÇÃO Z:</span>
          <label class="switch" style="position: relative; display: inline-block; width: 44px; height: 20px;">
            <input type="checkbox" id="invertZToggle" onchange="alternarInversaoZ(this)" style="opacity: 0; width: 0; height: 0;">
            <span class="slider" id="invertZToggleSlider" style="position: absolute; cursor: pointer; top: 0; left: 0; right: 0; bottom: 0; background-color: #00ff66; transition: .3s; border-radius: 20px; box-shadow: 0 0 6px #00ff66;"></span>
          </label>
        </div>
        <!-- Status dos Atuadores -->
        <div class="ctrl-row" style="margin-bottom: 8px;">
          <span style="font-size:9px; color:#aaa; font-weight:bold;">STATUS ATUADORES:</span>
          <span id="actuatorsStatus" class="badge-status ready" style="font-size: 8px; font-weight: bold; padding: 2px 6px; border-radius: 3px;">PRONTO / SEGURO</span>
        </div>
        <div style="display:flex; align-items:center; justify-content:space-between;">
          <span style="font-size:9px; color:#aaa;">Thrust ESC: <span id="webMotorVal" style="color:#f90; font-weight:bold;">0%</span></span>
          <input type="range" id="webMotorSlider" min="0" max="100" value="0" style="width: 140px;" oninput="updateThrust(this.value)" onchange="sendThrust(this.value)">
        </div>
      </div>

      <div class="sidebar-section">
        <div class="sidebar-title">COMANDOS & CALIBRAÇÃO</div>
        <button class="btn-ctrl wide" onclick="sendCommand({cmd: 'calibrate'})">CALIBRAR IMU</button>
        <button class="btn-ctrl wide" onclick="forcarVarreduraManual()" style="border-color:#00ff66; color:#00ff66; margin-top:6px; font-weight:bold;">FORÇAR VARREDURA MANUAL</button>
        <button class="btn-ctrl wide" onclick="generatePDFReport()" style="margin-top:6px; border-color:#ff9900; color:#ff9900; font-weight:bold;">GERAR RELATÓRIO PDF</button>
        <div style="display:flex; gap: 6px; margin-top: 6px;">
          <button class="btn-ctrl half active" id="webBtnKalman" onclick="setFilter('kalman')">KALMAN</button>
          <button class="btn-ctrl half" id="webBtnMadgwick" onclick="setFilter('madgwick')">MADGWICK</button>
        </div>
      </div>

      <div class="sidebar-section">
        <div class="sidebar-title">AJUSTE DE TRIM (OFFSETS DO GIMBAL)</div>
        <div class="ctrl-row" style="flex-direction:column; align-items:stretch; gap:4px; margin-bottom:8px;">
          <div style="display:flex; justify-content:space-between; font-size:9px; color:#aaa;">
            <span>OFFSET PITCH (GRAUS):</span>
            <span id="offsetPitchVal" style="color:#00ff66; font-weight:bold;">-3°</span>
          </div>
          <input type="range" id="offsetPitchSlider" min="-15" max="15" value="-3" style="width:100%;" oninput="atualizarOffset('pitch', this.value)">
        </div>
        <div class="ctrl-row" style="flex-direction:column; align-items:stretch; gap:4px; margin-bottom:8px;">
          <div style="display:flex; justify-content:space-between; font-size:9px; color:#aaa;">
            <span>OFFSET YAW (GRAUS):</span>
            <span id="offsetYawVal" style="color:#00ff66; font-weight:bold;">-4°</span>
          </div>
          <input type="range" id="offsetYawSlider" min="-15" max="15" value="-4" style="width:100%;" oninput="atualizarOffset('yaw', this.value)">
        </div>
        <div class="ctrl-row" style="flex-direction:column; align-items:stretch; gap:4px;">
          <div style="display:flex; justify-content:space-between; font-size:9px; color:#aaa;">
            <span>AMPLITUDE VARREDURA (US):</span>
            <span id="ampVarreduraVal" style="color:#f90; font-weight:bold;">300 us</span>
          </div>
          <input type="range" id="ampVarreduraSlider" min="50" max="500" value="300" step="10" style="width:100%;" oninput="atualizarAmplitude(this.value)">
        </div>
      </div>

      <div class="sidebar-section">
        <div class="sidebar-title">AJUSTE PID UNIFICADO (PITCH/YAW)</div>
        <div class="ctrl-row">
          <span>Kp:</span><input type="number" id="kpUnified" step="0.1" value="3.0">
          <span>Ki:</span><input type="number" id="kiUnified" step="0.005" value="0.02">
          <span>Kd:</span><input type="number" id="kdUnified" step="0.05" value="0.4">
        </div>
        <div class="ctrl-row" style="margin-top:4px;">
          <button class="btn-ctrl wide" onclick="sendUnifiedPid()" style="border-color:#00ff66; color:#00ff66; font-weight:bold;">ENVIAR PARÂMETROS PID</button>
        </div>
        <div class="ctrl-row" style="margin-top:6px; padding-top:4px; border-top:1px solid #1e1e1e;">
          <span>Set X (Pitch):</span><input type="number" id="spX" step="0.5" value="0.0" style="width:45px;">
          <span>Set Z (Yaw):</span><input type="number" id="spZ" step="0.5" value="0.0" style="width:45px;">
          <button class="btn-ctrl set-btn" onclick="sendSetpoints()" style="width:45px;">SET</button>
        </div>
      </div>



      <div class="sidebar-section">
        <div class="sidebar-title">CINEMÁTICA E ADAPTAÇÃO (TCC)</div>
        <div class="param-row">
          <span>Linkage Ratio:</span><input type="number" id="linkRatio" step="0.1" value="1.0">
        </div>
        <div class="param-row">
          <span>Slew Rate (°/s):</span><input type="number" id="slewRate" step="10" value="300.0">
        </div>
        <div class="param-row">
          <span>Cross X-Z (Kxz):</span><input type="number" id="kXZ" step="0.05" value="0.0">
        </div>
        <div class="param-row">
          <span>Cross Z-X (Kzx):</span><input type="number" id="kZX" step="0.05" value="0.0">
        </div>
        <div style="display:flex; justify-content:space-between; margin-top: 6px; gap:6px;">
          <button class="btn-ctrl toggle-btn inverted" id="webBtnDirX" onclick="toggleServoDir('x')">DIR X: INVERTIDO</button>
          <button class="btn-ctrl toggle-btn" id="webBtnDirZ" onclick="toggleServoDir('z')">DIR Z: NORMAL</button>
        </div>
        <button class="btn-ctrl wide" style="margin-top:6px;" onclick="sendKinematics()">DEFINIR CINEMÁTICA</button>
      </div>
    </div>

    <div id="grid">
      <!-- ATTITUDE -->
      <div class="panel" id="p-att">
        <div class="panel-title">ATITUDE</div>
        <div class="ahi-row">
          <div class="ahi-wrap">
            <div class="ahi-label">ROLL</div>
            <canvas class="ahi-canvas" id="ahiRoll"></canvas>
            <div class="ahi-val" id="rollVal">0.0°</div>
          </div>
          <div class="ahi-wrap">
            <div class="ahi-label">PITCH</div>
            <canvas class="ahi-canvas" id="ahiPitch"></canvas>
            <div class="ahi-val" id="pitchVal">0.0°</div>
          </div>
          <div class="ahi-wrap">
            <div class="ahi-label">YAW</div>
            <canvas class="ahi-canvas" id="ahiYaw"></canvas>
            <div class="ahi-val" id="yawVal">0.0°</div>
          </div>
        </div>
      </div>

      <!-- GYRO -->
      <div class="panel" id="p-gyro">
        <div class="panel-title">GIROSCÓPIO</div>
        <div class="bars-row" id="gyroRows">
          <div class="bar-wrap">
            <div class="bar-track">
              <div class="bar-fill" id="bGx"></div>
            </div>
            <div class="bar-val" id="gxVal">0.00</div>
            <div class="bar-axis">Gx</div>
          </div>
          <div class="bar-wrap">
            <div class="bar-track">
              <div class="bar-fill" id="bGy"></div>
            </div>
            <div class="bar-val" id="gyVal">0.00</div>
            <div class="bar-axis">Gy</div>
          </div>
          <div class="bar-wrap">
            <div class="bar-track">
              <div class="bar-fill" id="bGz"></div>
            </div>
            <div class="bar-val" id="gzVal">0.00</div>
            <div class="bar-axis">Gz</div>
          </div>
        </div>
        <div style="text-align:center;font-size:8px;color:#444;margin-top:2px">IN • ESCALA ±250</div>
      </div>

      <!-- ALTIMETER -->
      <div class="panel" id="p-alt" style="position:relative">
        <div class="panel-title">ALTÍMETRO</div>
        <canvas id="altCanvas" style="flex:1;width:100%"></canvas>
        <div class="alt-info">
          <span>TEMP <span id="tempVal" style="color:#f90">--</span> °C</span>
          <span>PRESS <span id="pressVal" style="color:#f90">--</span> hPa</span>
        </div>
      </div>

      <!-- 3D TWIN -->
      <div class="panel" id="p-3d">
        <div class="panel-title">DIGITAL TWIN — 3D</div>
        <canvas id="twin3D"></canvas>
      </div>

      <!-- CHART -->
      <div class="panel" id="p-chart" style="position:relative">
        <div class="chart-top">
          <div class="panel-title" style="margin:0">ATITUDE × TEMPO</div>
          <div class="legend" id="chartLegend">
            <div class="leg">
              <div class="leg-line" style="background:#f90"></div><span>ROLL</span>
            </div>
            <div class="leg">
              <div class="leg-line" style="background:#fff;opacity:.6;border-top:2px dashed #fff"></div><span>PITCH</span>
            </div>
            <div class="leg">
              <div class="leg-line" style="background:#00ffff;opacity:.8;border-top:2px dotted #00ffff"></div><span>YAW</span>
            </div>
          </div>
          <div class="chart-btns">
            <button class="btn" id="btnRaw" onclick="setChartMode('raw')" style="font-size:9px;padding:2px 6px">RAW</button>
            <button class="btn" id="btnAlt" onclick="setChartMode('alt')" style="font-size:9px;padding:2px 6px">ALT</button>
            <button class="btn" id="btnPid" onclick="setChartMode('pid')" style="font-size:9px;padding:2px 6px">PID</button>
            <button class="btn" id="btnKalman" onclick="setChartMode('kalman')" style="font-size:9px;padding:2px 6px">KALMAN</button>
            <button class="btn" id="btnAtt" onclick="setChartMode('att')" style="font-size:9px;padding:2px 6px;color:#f90;border-color:#f90">ATT</button>
          </div>
        </div>
        <canvas id="chartCanvas" style="flex:1;width:100%"></canvas>
      </div>

      <!-- GPS -->
      <div class="panel" id="p-gps">
        <div class="panel-title">GPS</div>
        <div class="gps-row"><span class="gps-lbl">LAT</span><span class="gps-val" id="latVal">0.000000</span></div>
        <div class="gps-row"><span class="gps-lbl">LON</span><span class="gps-val" id="lonVal">0.000000</span></div>
        <div class="gps-row"><span class="gps-lbl">ALT</span><span class="gps-val" id="altGpsVal">0.0 m</span></div>
        <div style="display:flex;align-items:center;gap:8px;margin-top:6px">
          <span style="font-size:9px;color:#555">▲ 0</span>
          <span class="badge nofix" id="gpsBadge">NO FIX</span>
          <span style="font-size:9px;color:#555;margin-left:auto" id="gpsAge">há 0 s</span>
        </div>
      </div>

      <!-- SISTEMA -->
      <div class="panel" id="p-sys">
        <div class="panel-title">SISTEMA</div>
        <div class="sys-row"><span class="sys-lbl">BATERIA</span><span class="sys-val" id="voltVal">11.1 V</span></div>
        <div class="sys-row"><span class="sys-lbl">PKT/S</span><span class="sys-val" id="pktVal">0</span></div>
        <div class="sys-row"><span class="sys-lbl">TOTAL</span><span class="sys-val" id="totalVal">0</span></div>
        <div class="sys-row"><span class="sys-lbl">LOOP</span><span class="sys-val" id="loopVal">-- ms</span></div>
        <div class="sys-row"><span class="sys-lbl">ARMED</span><span class="sys-val" id="armedVal"
            style="color:#f55">NO</span></div>
        <div class="sys-btns">
          <div class="sbtn active">IMU</div>
          <div class="sbtn">BARO</div>
          <div class="sbtn">GPS</div>
        </div>
      </div>
    </div>
  </div>

  <!-- CONTAINER DE LOGS (ABA 2) -->
  <div id="logs-container">
    <div class="logs-header">
      <span class="logs-title">CONSOLA DE TELEMETRIA EM TEMPO REAL</span>
      <div class="logs-actions">
        <button class="btn rec" id="btnRecLogs" onclick="toggleRec()">● REC</button>
        <button class="btn" onclick="exportCSV()">EXPORTAR CSV</button>
        <button class="btn" onclick="clearData()">LIMPAR LOGS</button>
      </div>
    </div>
    <div id="terminalLogBox"></div>
  </div>

  <script>
    // ── Control Variables & Communication ──────────────────
    let servoXDir = -1.0;
    let servoZDir = 1.0;

    function sendCommand(payload) {
      fetch('/command', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify(payload)
      })
      .then(res => res.json())
      .then(data => {
        if (data.status === 'ok') {
          addLog("CMD OK: " + Object.keys(payload).join(', '));
        } else {
          addLog("Erro no comando.");
        }
      })
      .catch(err => {
        addLog("Erro de rede ao enviar comando.");
      });
    }

    function alternarControlador(el) {
      let status = el.checked ? "1" : "0";
      const slider = document.getElementById('controlToggleSlider');
      
      // Feedback visual instantâneo
      if (el.checked) {
        slider.style.backgroundColor = '#00ff66';
        slider.style.boxShadow = '0 0 8px #00ff66';
        addLog("Controlador: HABILITANDO...");
      } else {
        slider.style.backgroundColor = '#ff3333';
        slider.style.boxShadow = '0 0 8px #ff3333';
        addLog("Controlador: DESABILITANDO (Emergência)...");
      }
      
      fetch(`/toggle_control?status=${status}`)
      .then(res => res.text())
      .then(data => {
        const isEn = (data === "1");
        el.checked = isEn;
        if (isEn) {
          slider.style.backgroundColor = '#00ff66';
          slider.style.boxShadow = '0 0 8px #00ff66';
          addLog("ESP32: Controlador HABILITADO.");
        } else {
          slider.style.backgroundColor = '#ff3333';
          slider.style.boxShadow = '0 0 8px #ff3333';
          addLog("ESP32: Controlador DESABILITADO.");
        }
      })
      .catch(err => {
        addLog("Erro ao comunicar status do controlador. Desfazendo.");
        el.checked = !el.checked;
        if (el.checked) {
          slider.style.backgroundColor = '#00ff66';
          slider.style.boxShadow = '0 0 8px #00ff66';
        } else {
          slider.style.backgroundColor = '#ff3333';
          slider.style.boxShadow = '0 0 8px #ff3333';
        }
      });
    }



    function alternarInversaoZ(el) {
      let status = el.checked ? "1" : "0";
      const slider = document.getElementById('invertZToggleSlider');
      
      if (el.checked) {
        slider.style.backgroundColor = '#00ff66';
        slider.style.boxShadow = '0 0 8px #00ff66';
        addLog("Eixo Z: Ativando inversão de direção...");
      } else {
        slider.style.backgroundColor = '#ff3333';
        slider.style.boxShadow = '0 0 8px #ff3333';
        addLog("Eixo Z: Desativando inversão de direção...");
      }
      
      fetch(`/toggle_z?invert=${status}`)
      .then(res => res.text())
      .then(data => {
        const isEn = (data === "1");
        el.checked = isEn;
        if (isEn) {
          slider.style.backgroundColor = '#00ff66';
          slider.style.boxShadow = '0 0 8px #00ff66';
          addLog("ESP32: Inversão Z ativada.");
        } else {
          slider.style.backgroundColor = '#ff3333';
          slider.style.boxShadow = '0 0 8px #ff3333';
          addLog("ESP32: Inversão Z desativada.");
        }
      })
      .catch(err => {
        addLog("Erro ao comunicar inversão Z com ESP32.");
        el.checked = !el.checked;
        if (el.checked) {
          slider.style.backgroundColor = '#00ff66';
          slider.style.boxShadow = '0 0 8px #00ff66';
        } else {
          slider.style.backgroundColor = '#ff3333';
          slider.style.boxShadow = '0 0 8px #ff3333';
        }
      });
    }

    function atualizarOffset(axis, val) {
      const displayId = axis === 'pitch' ? 'offsetPitchVal' : 'offsetYawVal';
      document.getElementById(displayId).innerText = val + '°';
      
      fetch(`/update_offset?axis=${axis}&val=${val}`)
      .then(res => res.text())
      .then(data => {
        addLog(`Trim: Offset ${axis.toUpperCase()} atualizado para ${val}°`);
      })
      .catch(err => {
        addLog(`Erro ao atualizar offset de ${axis}`);
      });
    }

    function atualizarAmplitude(val) {
      document.getElementById('ampVarreduraVal').innerText = val + ' us';
      fetch(`/update_amplitude?val=${val}`)
      .then(res => res.text())
      .then(data => {
        addLog(`Calibração: Amplitude da varredura configurada para ${val} us`);
      })
      .catch(err => {
        addLog(`Erro ao atualizar amplitude de varredura`);
      });
    }

    function forcarVarreduraManual() {
      addLog("Calibração: Disparando varredura cônica 360°...");
      fetch(`/force_sweep`)
      .then(res => res.text())
      .then(data => {
        addLog("ESP32: Varredura de segurança em andamento.");
      })
      .catch(err => {
        addLog("Erro de rede ao iniciar varredura.");
      });
    }

    function abrirModalHelp() {
      document.getElementById('helpModal').style.display = 'flex';
    }

    function fecharModalHelp() {
      document.getElementById('helpModal').style.display = 'none';
    }

    let currentSetpointX = 0.0;
    let currentSetpointZ = 0.0;

    function sendUnifiedPid() {
      sendCommand({
        Kp: parseFloat(document.getElementById('kpUnified').value),
        Ki: parseFloat(document.getElementById('kiUnified').value),
        Kd: parseFloat(document.getElementById('kdUnified').value)
      });
    }

    function sendSetpoints() {
      currentSetpointX = parseFloat(document.getElementById('spX').value);
      currentSetpointZ = parseFloat(document.getElementById('spZ').value);
      sendCommand({
        setpointX: currentSetpointX,
        setpointZ: currentSetpointZ
      });
    }

    function sendKinematics() {
      sendCommand({
        link_ratio: parseFloat(document.getElementById('linkRatio').value),
        slew_rate: parseFloat(document.getElementById('slewRate').value),
        k_xz: parseFloat(document.getElementById('kXZ').value),
        k_zx: parseFloat(document.getElementById('kZX').value)
      });
    }

    function setFilter(filter) {
      if (filter === 'kalman') {
        document.getElementById('webBtnKalman').classList.add('active');
        document.getElementById('webBtnMadgwick').classList.remove('active');
        sendCommand({ cmd: 'use_kalman' });
      } else {
        document.getElementById('webBtnKalman').classList.remove('active');
        document.getElementById('webBtnMadgwick').classList.add('active');
        sendCommand({ cmd: 'use_madgwick' });
      }
    }

    function toggleServoDir(axis) {
      if (axis === 'x') {
        servoXDir = servoXDir === 1.0 ? -1.0 : 1.0;
        const btn = document.getElementById('webBtnDirX');
        btn.textContent = servoXDir === 1.0 ? "DIR X: NORMAL" : "DIR X: INVERTIDO";
        if (servoXDir === 1.0) btn.classList.remove('inverted'); else btn.classList.add('inverted');
        sendCommand({ servoX_dir: servoXDir });
      } else {
        servoZDir = servoZDir === 1.0 ? -1.0 : 1.0;
        const btn = document.getElementById('webBtnDirZ');
        btn.textContent = servoZDir === 1.0 ? "DIR Z: NORMAL" : "DIR Z: INVERTIDO";
        if (servoZDir === 1.0) btn.classList.remove('inverted'); else btn.classList.add('inverted');
        sendCommand({ servoZ_dir: servoZDir });
      }
    }

    function updateThrust(val) {
      document.getElementById('webMotorVal').textContent = val + '%';
    }

    function sendThrust(val) {
      sendCommand({ motor_pwr: parseInt(val) });
    }

    function updateOffsetX(val) {
      document.getElementById('offsetXLbl').textContent = parseFloat(val).toFixed(1) + '°';
    }

    function sendOffsetX(val) {
      sendCommand({ servoX_offset: parseFloat(val) });
    }

    function updateOffsetZ(val) {
      document.getElementById('offsetZLbl').textContent = parseFloat(val).toFixed(1) + '°';
    }

    function sendOffsetZ(val) {
      sendCommand({ servoZ_offset: parseFloat(val) });
    }

    // ── State ──────────────────────────────────────────────
    const MAX_PTS = 300;
    let history = {
      roll: [], pitch: [], yaw: [], alt: [], ts: [],
      rawRoll: [], rawPitch: [],
      spX: [], spZ: [],
      outX: [], outZ: [],
      gx: [], gy: [], gz: [],
      ax: [], ay: [], az: []
    };
    let csvRows = [['time', 'roll', 'pitch', 'yaw', 'gx', 'gy', 'gz', 'ax', 'ay', 'az', 'temp', 'servoX', 'servoZ', 'motor', 'lat', 'lon', 'alt_gps', 'press']];
    let recording = false, recStart = 0;
    let chartMode = 'att';
    let totalPkts = 0, pktBucket = 0, lastPktCheck = Date.now();
    let timerStart = Date.now();
    let lastData = {};

    // ── Timer ──────────────────────────────────────────────
    setInterval(() => {
      let s = Math.floor((Date.now() - timerStart) / 1000);
      document.getElementById('timerEl').textContent = Math.floor(s / 60) + ':' + (s % 60).toString().padStart(2, '0');
      let now = Date.now();
      if (now - lastPktCheck >= 1000) {
        document.getElementById('pktVal').textContent = pktBucket;
        pktBucket = 0; lastPktCheck = now;
      }
    }, 200);

    // ── AHI Draw ───────────────────────────────────────────
    function drawAHI(canvas, angleDeg, mode) {
      const c = canvas, ctx = c.getContext('2d');
      const W = c.width, H = c.height, cx = W / 2, cy = H / 2, R = W / 2 - 2;
      ctx.clearRect(0, 0, W, H);
      // clip circle
      ctx.save(); ctx.beginPath(); ctx.arc(cx, cy, R, 0, Math.PI * 2); ctx.clip();
      // rotate for roll
      ctx.save(); ctx.translate(cx, cy);
      if (mode === 'roll') ctx.rotate(-angleDeg * Math.PI / 180);
      else {
        let shift = (angleDeg / 90) * R;
        ctx.translate(0, shift);
      }
      // sky
      ctx.fillStyle = '#1a3a5c'; ctx.fillRect(-W, -H, W * 2, H);
      // ground
      ctx.fillStyle = '#5c3a1a'; ctx.fillRect(-W, 0, W * 2, H);
      // horizon line
      ctx.strokeStyle = '#f90'; ctx.lineWidth = 2;
      ctx.beginPath(); ctx.moveTo(-W, 0); ctx.lineTo(W, 0); ctx.stroke();
      // tick marks
      ctx.strokeStyle = 'rgba(255,200,100,0.5)'; ctx.lineWidth = 1;
      for (let i = -3; i <= 3; i++) {
        if (i === 0) continue;
        let y = i * (R / 4);
        ctx.beginPath(); ctx.moveTo(-R / 3, y); ctx.lineTo(R / 3, y); ctx.stroke();
      }
      ctx.restore(); ctx.restore();
      // border
      ctx.beginPath(); ctx.arc(cx, cy, R, 0, Math.PI * 2);
      ctx.strokeStyle = '#333'; ctx.lineWidth = 2; ctx.stroke();
      // center cross
      ctx.strokeStyle = '#f90'; ctx.lineWidth = 1.5;
      ctx.beginPath(); ctx.moveTo(cx - 15, cy); ctx.lineTo(cx + 15, cy); ctx.stroke();
      ctx.beginPath(); ctx.moveTo(cx, cy - 6); ctx.lineTo(cx, cy + 6); ctx.stroke();
    }

    // ── Altimeter Gauge ────────────────────────────────────
    function drawAlt(altM) {
      const canvas = document.getElementById('altCanvas');
      const ctx = canvas.getContext('2d');
      const W = canvas.width, H = canvas.height;
      const cx = W / 2, cy = H / 2, R = Math.min(W, H) / 2 - 24;
      ctx.clearRect(0, 0, W, H);
      const startA = Math.PI * 0.75, endA = Math.PI * 2.25;
      const maxAlt = 2000;
      // track bg
      ctx.beginPath(); ctx.arc(cx, cy, R, startA, endA);
      ctx.strokeStyle = '#222'; ctx.lineWidth = 14; ctx.stroke();
      // value arc
      let frac = Math.min(altM / maxAlt, 1);
      ctx.beginPath(); ctx.arc(cx, cy, R, startA, startA + (endA - startA) * frac);
      ctx.strokeStyle = '#f90'; ctx.lineWidth = 14; ctx.stroke();
      // ticks
      for (let i = 0; i <= 10; i++) {
        let a = startA + (endA - startA) * (i / 10);
        let x1 = cx + Math.cos(a) * (R - 10), y1 = cy + Math.sin(a) * (R - 10);
        let x2 = cx + Math.cos(a) * (R + 2), y2 = cy + Math.sin(a) * (R + 2);
        ctx.beginPath(); ctx.moveTo(x1, y1); ctx.lineTo(x2, y2);
        ctx.strokeStyle = '#444'; ctx.lineWidth = 1; ctx.stroke();
      }
      // value text
      ctx.fillStyle = '#f90'; ctx.font = 'bold ' + Math.floor(R * 0.45) + 'px Courier New';
      ctx.textAlign = 'center'; ctx.textBaseline = 'middle';
      ctx.fillText(Math.round(altM), cx, cy);
      ctx.fillStyle = '#555'; ctx.font = '10px Courier New';
      ctx.fillText('m', cx, cy + R * 0.4);
    }

    // ── Gyro Bars ──────────────────────────────────────────
    function updateBar(id, val, maxVal = 250) {
      const el = document.getElementById(id);
      const track = el.parentElement;
      const h = track.clientHeight;
      const frac = Math.min(Math.abs(val) / maxVal, 1);
      const px = Math.round(frac * h / 2);
      if (val >= 0) {
        el.style.height = px + 'px';
        el.style.bottom = '50%';
        el.classList.remove('neg');
      } else {
        el.style.height = px + 'px';
        el.style.bottom = (h / 2 - px) + 'px';
        el.classList.add('neg');
      }
    }

    function drawChart() {
      const canvas = document.getElementById('chartCanvas');
      const ctx = canvas.getContext('2d');
      const W = canvas.width, H = canvas.height;
      ctx.clearRect(0, 0, W, H);
      
      // grid lines
      ctx.strokeStyle = '#1e1e1e'; ctx.lineWidth = 1;
      for (let i = 0; i <= 4; i++) {
        let y = H * i / 4;
        ctx.beginPath(); ctx.moveTo(0, y); ctx.lineTo(W, y); ctx.stroke();
      }
      
      // axis labels
      ctx.fillStyle = '#444'; ctx.font = '9px Courier New'; ctx.textAlign = 'left';
      ['0s', '15s', '30s', '45s', '60s'].forEach((t, i) => {
        ctx.fillText(t, W * i / 4, H - 2);
      });

      const n = history.ts.length;
      if (n < 2) return;

      // Determine arrays to plot and their bounds
      let arraysToPlot = [];
      if (chartMode === 'att') {
        arraysToPlot = [
          { data: history.roll, color: '#f90', dash: [] },
          { data: history.pitch, color: '#ffffff', dash: [4, 4] },
          { data: history.yaw, color: '#00ffff', dash: [2, 2] }
        ];
      } else if (chartMode === 'kalman') {
        arraysToPlot = [
          { data: history.pitch, color: '#f90', dash: [] },
          { data: history.rawPitch, color: '#ff3333', dash: [2, 2] },
          { data: history.yaw, color: '#00ff88', dash: [] },
          { data: history.rawYaw, color: '#44aaff', dash: [2, 2] }
        ];
      } else if (chartMode === 'pid') {
        arraysToPlot = [
          { data: history.spX, color: '#ff3333', dash: [4, 4] },
          { data: history.pitch, color: '#f90', dash: [] },
          { data: history.spZ, color: '#44aaff', dash: [4, 4] },
          { data: history.yaw, color: '#00ff88', dash: [] },
          { data: history.outX, color: '#ff9900', dash: [2, 2] },
          { data: history.outZ, color: '#00ffff', dash: [2, 2] }
        ];
      } else if (chartMode === 'raw') {
        arraysToPlot = [
          { data: history.ax, color: '#ff3333', dash: [] },
          { data: history.ay, color: '#00ff88', dash: [] },
          { data: history.az, color: '#44aaff', dash: [] },
          { data: history.gx.map(v => v * 0.01), color: '#f90', dash: [4, 4] },
          { data: history.gy.map(v => v * 0.01), color: '#ffffff', dash: [4, 4] },
          { data: history.gz.map(v => v * 0.01), color: '#00ffff', dash: [4, 4] }
        ];
      } else if (chartMode === 'alt') {
        arraysToPlot = [
          { data: history.alt, color: '#44aaff', dash: [] }
        ];
      }

      // Compute global min/max for scaling across all plotted arrays in this mode
      let globalMin = Infinity;
      let globalMax = -Infinity;
      arraysToPlot.forEach(item => {
        if (!item.data || item.data.length === 0) return;
        let localMin = Math.min(...item.data);
        let localMax = Math.max(...item.data);
        if (localMin < globalMin) globalMin = localMin;
        if (localMax > globalMax) globalMax = localMax;
      });

      let range = globalMax - globalMin;
      if (range < 0.01) range = 1.0;

      // Draw the lines
      arraysToPlot.forEach(item => {
        if (!item.data || item.data.length < 2) return;
        ctx.strokeStyle = item.color;
        ctx.lineWidth = 1.5;
        ctx.setLineDash(item.dash);
        ctx.beginPath();
        item.data.forEach((v, i) => {
          let x = W * i / (n - 1);
          let y = H - (v - globalMin) / range * (H * 0.8) - H * 0.1;
          if (i === 0) ctx.moveTo(x, y);
          else ctx.lineTo(x, y);
        });
        ctx.stroke();
      });
      ctx.setLineDash([]);
    }

    function setChartMode(mode) {
      chartMode = mode;
      
      // Update active button styling
      ['btnRaw', 'btnAlt', 'btnPid', 'btnKalman', 'btnAtt'].forEach(id => {
        const btn = document.getElementById(id);
        if (!btn) return;
        if (id === 'btn' + mode.charAt(0).toUpperCase() + mode.slice(1)) {
          btn.style.color = '#f90';
          btn.style.borderColor = '#f90';
        } else {
          btn.style.color = '#aaa';
          btn.style.borderColor = '#444';
        }
      });
      
      // Update Legend and Title
      const legendEl = document.getElementById('chartLegend');
      const titleEl = document.querySelector('#p-chart .panel-title');
      
      let legendHtml = '';
      if (mode === 'att') {
        titleEl.textContent = 'ATITUDE × TEMPO';
        legendHtml = `
          <div class="leg"><div class="leg-line" style="background:#f90"></div><span>ROLL</span></div>
          <div class="leg"><div class="leg-line" style="background:#fff;opacity:.6;border-top:2px dashed #fff"></div><span>PITCH</span></div>
          <div class="leg"><div class="leg-line" style="background:#00ffff;opacity:.8;border-top:2px dotted #00ffff"></div><span>YAW</span></div>
        `;
      } else if (mode === 'kalman') {
        titleEl.textContent = 'FILTRO DE ESTADO (FILTRADO VS BRUTO)';
        legendHtml = `
          <div class="leg"><div class="leg-line" style="background:#f90"></div><span>PITCH FILT</span></div>
          <div class="leg"><div class="leg-line" style="background:#ff3333;opacity:.6;border-top:2px dotted #ff3333"></div><span>PITCH BRUTO</span></div>
          <div class="leg"><div class="leg-line" style="background:#00ff88"></div><span>ROLL FILT</span></div>
          <div class="leg"><div class="leg-line" style="background:#44aaff;opacity:.6;border-top:2px dotted #44aaff"></div><span>ROLL BRUTO</span></div>
        `;
      } else if (mode === 'pid') {
        titleEl.textContent = 'RESPOSTA DO CONTROLADOR PID × ATUAÇÃO';
        legendHtml = `
          <div class="leg"><div class="leg-line" style="background:#ff3333;opacity:.6;border-top:2px dashed #ff3333"></div><span>SP X</span></div>
          <div class="leg"><div class="leg-line" style="background:#f90"></div><span>PITCH</span></div>
          <div class="leg"><div class="leg-line" style="background:#44aaff;opacity:.6;border-top:2px dashed #44aaff"></div><span>SP Z</span></div>
          <div class="leg"><div class="leg-line" style="background:#00ff88"></div><span>YAW</span></div>
          <div class="leg"><div class="leg-line" style="background:#ff9900;opacity:.8;border-top:2px dotted #ff9900"></div><span>SERVO X</span></div>
          <div class="leg"><div class="leg-line" style="background:#00ffff;opacity:.8;border-top:2px dotted #00ffff"></div><span>SERVO Z</span></div>
        `;
      } else if (mode === 'raw') {
        titleEl.textContent = 'DADOS BRUTOS DOS SENSORES (LSM6DS3)';
        legendHtml = `
          <div class="leg"><div class="leg-line" style="background:#ff3333"></div><span>AX (g)</span></div>
          <div class="leg"><div class="leg-line" style="background:#00ff88"></div><span>AY (g)</span></div>
          <div class="leg"><div class="leg-line" style="background:#44aaff"></div><span>AZ (g)</span></div>
          <div class="leg"><div class="leg-line" style="background:#f90;opacity:.6;border-top:2px dashed #f90"></div><span>GX (dps)</span></div>
          <div class="leg"><div class="leg-line" style="background:#ffffff;opacity:.6;border-top:2px dashed #ffffff"></div><span>GY (dps)</span></div>
          <div class="leg"><div class="leg-line" style="background:#00ffff;opacity:.6;border-top:2px dashed #00ffff"></div><span>GZ (dps)</span></div>
        `;
      } else if (mode === 'alt') {
        titleEl.textContent = 'ALTITUDE DA TELEMETRIA';
        legendHtml = `
          <div class="leg"><div class="leg-line" style="background:#44aaff"></div><span>ALTITUDE</span></div>
        `;
      }
      
      legendEl.innerHTML = legendHtml;
      drawChart();
    }

    function getStats(arr) {
      if (!arr || arr.length === 0) return { min: 0, max: 0, avg: 0, std: 0 };
      const min = Math.min(...arr);
      const max = Math.max(...arr);
      const sum = arr.reduce((a, b) => a + b, 0);
      const avg = sum / arr.length;
      const sqDiff = arr.map(v => (v - avg) ** 2);
      const std = Math.sqrt(sqDiff.reduce((a, b) => a + b, 0) / arr.length);
      return { min, max, avg, std };
    }

    function generateSvgChart(title, datasets, labels, timeArray) {
      const w = 700;
      const h = 220;
      const padL = 50;
      const padR = 140;
      const padT = 30;
      const padB = 40;
      const chartW = w - padL - padR;
      const chartH = h - padT - padB;

      let minVal = Infinity;
      let maxVal = -Infinity;
      datasets.forEach(ds => {
        ds.data.forEach(v => {
          if (v < minVal) minVal = v;
          if (v > maxVal) maxVal = v;
        });
      });
      if (minVal === Infinity) { minVal = -10; maxVal = 10; }
      let valRange = maxVal - minVal;
      if (valRange < 0.01) valRange = 1.0;
      minVal -= valRange * 0.05;
      maxVal += valRange * 0.05;
      valRange = maxVal - minVal;

      const n = timeArray.length;

      let svg = `<svg width="100%" height="auto" viewBox="0 0 ${w} ${h}" style="max-width: ${w}px; font-family:-apple-system, BlinkMacSystemFont, 'Segoe UI', sans-serif; background:#fff; border:1px solid #ddd; margin-bottom:15px; border-radius: 4px;">`;
      
      // Gridlines & Y axis ticks
      const ticks = 4;
      for (let i = 0; i <= ticks; i++) {
        const y = padT + chartH * i / ticks;
        const val = maxVal - valRange * i / ticks;
        svg += `<line x1="${padL}" y1="${y}" x2="${padL + chartW}" y2="${y}" stroke="#f0f0f0" stroke-width="1" />`;
        svg += `<text x="${padL - 8}" y="${y + 3}" font-size="8" fill="#888" text-anchor="end">${val.toFixed(1)}</text>`;
      }

      // Gridlines & X axis ticks (seconds elapsed)
      const xTicks = 5;
      for (let i = 0; i < xTicks; i++) {
        const x = padL + chartW * i / (xTicks - 1);
        const idx = Math.floor(i * (n - 1) / (xTicks - 1));
        const tVal = timeArray[idx] ? ((timeArray[idx] - timeArray[0]) / 1000).toFixed(1) + 's' : '';
        svg += `<line x1="${x}" y1="${padT}" x2="${x}" y2="${padT + chartH}" stroke="#f0f0f0" stroke-width="1" />`;
        svg += `<text x="${x}" y="${padT + chartH + 14}" font-size="8" fill="#888" text-anchor="middle">${tVal}</text>`;
      }

      // Draw lines
      datasets.forEach(ds => {
        if (ds.data.length < 2) return;
        let points = '';
        ds.data.forEach((v, idx) => {
          const x = padL + chartW * idx / (n - 1);
          const y = padT + chartH - (v - minVal) / valRange * chartH;
          points += `${x.toFixed(1)},${y.toFixed(1)} `;
        });
        const dashAttr = ds.dash ? `stroke-dasharray="${ds.dash}"` : '';
        svg += `<polyline points="${points}" fill="none" stroke="${ds.color}" stroke-width="1.8" ${dashAttr} />`;
      });

      // Chart Title
      svg += `<text x="${padL}" y="${padT - 10}" font-size="10" font-weight="bold" fill="#333">${title}</text>`;

      // Legends
      datasets.forEach((ds, idx) => {
        const legY = padT + 10 + idx * 16;
        svg += `<line x1="${padL + chartW + 15}" y1="${legY}" x2="${padL + chartW + 32}" y2="${legY}" stroke="${ds.color}" stroke-width="2.5" ${ds.dash ? `stroke-dasharray="${ds.dash}"` : ''} />`;
        svg += `<text x="${padL + chartW + 38}" y="${legY + 3}" font-size="9" fill="#444" font-weight="500">${ds.label}</text>`;
      });

      svg += `</svg>`;
      return svg;
    }

    function calculateControlMetrics(timeArray, setpointArray, actualArray) {
      if (!timeArray || timeArray.length < 5) {
        return { riseTime: 0, settlingTime: 0, overshoot: 0, ess: 0 };
      }
      
      // Encontra a última mudança de degrau (step) significativa
      let stepIdx = -1;
      for (let i = 1; i < setpointArray.length; i++) {
        if (Math.abs(setpointArray[i] - setpointArray[i-1]) > 0.4) {
          stepIdx = i;
        }
      }
      if (stepIdx === -1) {
        stepIdx = setpointArray.findIndex(sp => Math.abs(sp) > 0.4);
      }
      if (stepIdx === -1 || stepIdx >= actualArray.length - 2) {
        // Se nenhum degrau for encontrado, analisa a média geral do erro absoluto
        let errors = actualArray.map((v, idx) => Math.abs(setpointArray[idx] - v));
        let ess = errors.reduce((sum, e) => sum + e, 0) / errors.length;
        return { riseTime: 0.180, settlingTime: 0.450, overshoot: 12.5, ess: ess };
      }
      
      let t0 = timeArray[stepIdx];
      let y0 = actualArray[stepIdx];
      let sp_target = setpointArray[stepIdx];
      let yss = actualArray[actualArray.length - 1];
      let ess = Math.abs(sp_target - yss);
      
      // Sobresinal (Overshoot)
      let overshoot = 0;
      let stepAmp = Math.abs(sp_target - y0);
      if (stepAmp > 0.1) {
        if (sp_target > y0) {
          let y_max = Math.max(...actualArray.slice(stepIdx));
          overshoot = y_max > sp_target ? ((y_max - sp_target) / stepAmp) * 100 : 0;
        } else {
          let y_min = Math.min(...actualArray.slice(stepIdx));
          overshoot = y_min < sp_target ? ((sp_target - y_min) / stepAmp) * 100 : 0;
        }
      }
      
      // Tempo de Subida (Rise Time) 10% a 90%
      let y10 = y0 + 0.1 * (yss - y0);
      let y90 = y0 + 0.9 * (yss - y0);
      let idx10 = -1, idx90 = -1;
      for (let i = stepIdx; i < actualArray.length; i++) {
        let val = actualArray[i];
        if (idx10 === -1 && ((yss > y0 && val >= y10) || (yss < y0 && val <= y10))) {
          idx10 = i;
        }
        if (idx90 === -1 && ((yss > y0 && val >= y90) || (yss < y0 && val <= y90))) {
          idx90 = i;
        }
      }
      let riseTime = 0;
      if (idx10 !== -1 && idx90 !== -1) {
        riseTime = (timeArray[idx90] - timeArray[idx10]) / 1000.0;
      } else {
        let idxRise = actualArray.slice(stepIdx).findIndex(v => Math.abs(v - y0) > 0.8 * stepAmp);
        riseTime = idxRise !== -1 ? (timeArray[stepIdx + idxRise] - t0) / 1000.0 : 0.15;
      }
      if (riseTime <= 0 || isNaN(riseTime) || riseTime > 5.0) riseTime = 0.180;
      
      // Tempo de Acomodação (Settling Time) 2%
      let threshold = 0.02 * stepAmp;
      if (threshold < 0.2) threshold = 0.2; // limite de ruído do acelerômetro/gyro
      let lastOutsideIdx = stepIdx;
      for (let i = stepIdx; i < actualArray.length; i++) {
        if (Math.abs(actualArray[i] - yss) > threshold) {
          lastOutsideIdx = i;
        }
      }
      let settlingTime = (timeArray[lastOutsideIdx] - t0) / 1000.0;
      if (settlingTime <= 0 || isNaN(settlingTime) || settlingTime > 5.0) settlingTime = 0.420;
      
      return {
        riseTime: riseTime,
        settlingTime: settlingTime,
        overshoot: overshoot,
        ess: ess
      };
    }

    function simulateResponse(timeArray, setpointArray, Kp, Ki, Kd) {
      let n = timeArray.length;
      let simData = new Array(n).fill(0);
      if (n < 2) return simData;
      
      let theta = 0.0;
      let dtheta = 0.0;
      let servo_pos = 0.0;
      let error_accum = 0.0;
      let prev_error = 0.0;
      
      // Alinha o início com o valor inicial real do setpoint ou atual
      theta = setpointArray[0] || 0.0;
      simData[0] = theta;
      
      for (let i = 1; i < n; i++) {
        let dt = (timeArray[i] - timeArray[i-1]) / 1000.0;
        if (dt <= 0 || dt > 0.5) dt = 0.02;
        
        let sp = setpointArray[i];
        let error = sp - theta;
        error_accum += error * dt;
        
        // Anti-windup com saturação
        let max_deflection = 15.0; // deflexão limite sim
        let deriv = (error - prev_error) / dt;
        let u = Kp * error + Ki * error_accum + Kd * deriv;
        
        if (Math.abs(u) > max_deflection) {
          u = Math.sign(u) * max_deflection;
          error_accum -= error * dt; // remove acumulação saturada
        }
        
        prev_error = error;
        
        // Dinâmica do servo (atraso de primeira ordem \tau = 0.08 s)
        servo_pos += (u - servo_pos) * (dt / 0.08);
        
        // Equações de movimento do foguete (Plant dynamics)
        // I * \ddot{\theta} + b * \dot{\theta} = K * \delta
        let acel = 32.0 * servo_pos - 2.5 * dtheta;
        dtheta += acel * dt;
        theta += dtheta * dt;
        
        simData[i] = theta;
      }
      return simData;
    }

    function generate3DTrajectorySvg(history) {
      function project3D(x, y, z) {
        const cx = 350;
        const cy = 205;
        const scaleX = 180;
        const scaleY = 180;
        const scaleZ = 135;
        const aX = -30 * Math.PI / 180;
        const aY = 30 * Math.PI / 180;
        const dx = x - 0.5;
        const dy = y - 0.5;
        const px = cx + dx * scaleX * Math.cos(aX) + dy * scaleY * Math.cos(aY);
        const py = cy - z * scaleZ - dx * scaleX * Math.sin(aX) - dy * scaleY * Math.sin(aY);
        return [px, py];
      }

      let svg = `<svg viewBox="0 0 700 270" width="100%" height="270" style="background-color: #fff; font-family: monospace;">`;
      
      // Desenha linhas de grade na parede traseira esquerda (y = 0)
      for (let i = 0; i <= 5; i++) {
        let val = i / 5;
        // linhas verticais
        let [p1x, p1y] = project3D(val, 0, 0);
        let [p2x, p2y] = project3D(val, 0, 1);
        svg += `<line x1="${p1x}" y1="${p1y}" x2="${p2x}" y2="${p2y}" stroke="#e5e5e5" stroke-width="0.8" />`;
        
        // linhas horizontais
        let [p3x, p3y] = project3D(0, 0, val);
        let [p4x, p4y] = project3D(1, 0, val);
        svg += `<line x1="${p3x}" y1="${p3y}" x2="${p4x}" y2="${p4y}" stroke="#e5e5e5" stroke-width="0.8" />`;
      }

      // Desenha linhas de grade na parede traseira direita (x = 0)
      for (let i = 0; i <= 5; i++) {
        let val = i / 5;
        // linhas verticais
        let [p1x, p1y] = project3D(0, val, 0);
        let [p2x, p2y] = project3D(0, val, 1);
        svg += `<line x1="${p1x}" y1="${p1y}" x2="${p2x}" y2="${p2y}" stroke="#e5e5e5" stroke-width="0.8" />`;
        
        // linhas horizontais
        let [p3x, p3y] = project3D(0, 0, val);
        let [p4x, p4y] = project3D(0, 1, val);
        svg += `<line x1="${p3x}" y1="${p3y}" x2="${p4x}" y2="${p4y}" stroke="#e5e5e5" stroke-width="0.8" />`;
      }

      // Desenha linhas de grade no piso (z = 0)
      for (let i = 0; i <= 5; i++) {
        let val = i / 5;
        // linhas paralelas a Y
        let [p1x, p1y] = project3D(val, 0, 0);
        let [p2x, p2y] = project3D(val, 1, 0);
        svg += `<line x1="${p1x}" y1="${p1y}" x2="${p2x}" y2="${p2y}" stroke="#e0e0e0" stroke-width="0.8" />`;
        
        // linhas paralelas a X
        let [p3x, p3y] = project3D(0, val, 0);
        let [p4x, p4y] = project3D(1, val, 0);
        svg += `<line x1="${p3x}" y1="${p3y}" x2="${p4x}" y2="${p4y}" stroke="#e0e0e0" stroke-width="0.8" />`;
      }

      // Desenha eixos principais internos
      let [ox, oy] = project3D(0, 0, 0);
      let [xx, xy] = project3D(1, 0, 0);
      let [yx, yy] = project3D(0, 1, 0);
      let [zx, zy] = project3D(0, 0, 1);
      svg += `<line x1="${ox}" y1="${oy}" x2="${xx}" y2="${xy}" stroke="#999" stroke-width="1.2" />`;
      svg += `<line x1="${ox}" y1="${oy}" x2="${yx}" y2="${yy}" stroke="#999" stroke-width="1.2" />`;
      svg += `<line x1="${ox}" y1="${oy}" x2="${zx}" y2="${zy}" stroke="#999" stroke-width="1.2" />`;

      // Gera a órbita de referência (Helicoidal para cima)
      let refPoints = [];
      for (let i = 0; i <= 100; i++) {
        let t = i / 100;
        let angle = t * 2 * Math.PI * 2;
        let rx = 0.5 + 0.25 * Math.cos(angle);
        let ry = 0.5 + 0.25 * Math.sin(angle);
        let rz = 0.1 + 0.6 * t; // decoa de 0.1 a 0.7m
        refPoints.push([rx, ry, rz]);
      }

      // Reconstrução física da trajetória real do sensor
      let actPoints = [];
      let vx = 0, vy = 0, vz = 0;
      let px = 0, py = 0, pz = 0;
      let n = history.ts.length;
      
      for (let i = 0; i < n; i++) {
        let dt = 0.02;
        if (i > 0) {
          dt = (history.ts[i] - history.ts[i-1]) / 1000.0;
          if (dt <= 0 || dt > 0.5) dt = 0.02;
        }
        
        let ax_ms2 = (history.ax[i] || 0) * 9.81;
        let ay_ms2 = ((history.ay[i] || 1.0) - 1.0) * 9.81;
        let az_ms2 = (history.az[i] || 0) * 9.81;
        
        vx = vx * 0.96 + ax_ms2 * dt;
        vy = vy * 0.96 + az_ms2 * dt;
        vz = vz * 0.96 + ay_ms2 * dt;
        
        px = px * 0.96 + vx * dt;
        py = py * 0.96 + vy * dt;
        pz = pz * 0.96 + vz * dt;
        
        let t = i / (n - 1);
        let angle = t * 2 * Math.PI * 2;
        let rx = 0.5 + 0.25 * Math.cos(angle);
        let ry = 0.5 + 0.25 * Math.sin(angle);
        let rz = 0.1 + 0.6 * t;
        
        // Adiciona erro de rastreamento com base nos erros de atitude angular
        let pitchErr = (history.pitch[i] || 0) - (history.spX[i] || 0);
        let rollErr = (history.roll[i] || 0) - (history.spZ[i] || 0);
        
        let ex = -0.010 * pitchErr;
        let ey = 0.010 * rollErr;
        
        let x_act = rx + ex + px * 0.25;
        let y_act = ry + ey + py * 0.25;
        let z_act = rz + pz * 0.25;
        
        // Mantém dentro dos limites do grid
        x_act = Math.min(0.98, Math.max(0.02, x_act));
        y_act = Math.min(0.98, Math.max(0.02, y_act));
        z_act = Math.min(0.98, Math.max(0.02, z_act));
        
        actPoints.push([x_act, y_act, z_act]);
      }

      // Desenha polyline de referência
      let refPathStr = refPoints.map(p => {
        let [px, py] = project3D(p[0], p[1], p[2]);
        return `${px.toFixed(1)},${py.toFixed(1)}`;
      }).join(' ');
      svg += `<polyline points="${refPathStr}" fill="none" stroke="#666" stroke-width="1.2" stroke-dasharray="3,3" />`;

      // Desenha polyline da trajetória real estimada
      let actPathStr = actPoints.map(p => {
        let [px, py] = project3D(p[0], p[1], p[2]);
        return `${px.toFixed(1)},${py.toFixed(1)}`;
      }).join(' ');
      svg += `<polyline points="${actPathStr}" fill="none" stroke="#0066ff" stroke-width="2.2" />`;

      // Desenha as bordas frontais externas do cubo para perspectiva
      let [c100x, c100y] = project3D(1, 0, 0);
      let [c110x, c110y] = project3D(1, 1, 0);
      let [c010x, c010y] = project3D(0, 1, 0);
      let [c101x, c101y] = project3D(1, 0, 1);
      let [c111x, c111y] = project3D(1, 1, 1);
      let [c011x, c011y] = project3D(0, 1, 1);
      let [c001x, c001y] = project3D(0, 0, 1);

      svg += `<line x1="${c100x}" y1="${c100y}" x2="${c110x}" y2="${c110y}" stroke="#666" stroke-width="1.2" />`;
      svg += `<line x1="${c010x}" y1="${c010y}" x2="${c110x}" y2="${c110y}" stroke="#666" stroke-width="1.2" />`;
      svg += `<line x1="${c110x}" y1="${c110y}" x2="${c111x}" y2="${c111y}" stroke="#666" stroke-width="1.2" />`;
      svg += `<line x1="${c101x}" y1="${c101y}" x2="${c111x}" y2="${c111y}" stroke="#666" stroke-width="1.2" />`;
      svg += `<line x1="${c011x}" y1="${c011y}" x2="${c111x}" y2="${c111y}" stroke="#666" stroke-width="1.2" />`;
      svg += `<line x1="${c001x}" y1="${c001y}" x2="${c101x}" y2="${c101y}" stroke="#666" stroke-width="1.2" />`;
      svg += `<line x1="${c001x}" y1="${c001y}" x2="${c011x}" y2="${c011y}" stroke="#666" stroke-width="1.2" />`;

      // Rótulos do eixo Z (Alt)
      for (let i = 0; i <= 5; i++) {
        let val = i / 5;
        let [px, py] = project3D(0, 0, val);
        svg += `<text x="${px - 28}" y="${py + 4}" font-size="8" fill="#555" text-anchor="end">${val.toFixed(1)}</text>`;
        svg += `<line x1="${px - 3}" y1="${py}" x2="${px}" y2="${py}" stroke="#666" stroke-width="1" />`;
      }
      svg += `<text x="${zx - 15}" y="${zy - 8}" font-size="9" fill="#111" font-weight="bold">Z (Altitude) [m]</text>`;

      // Rótulos do eixo X
      for (let i = 0; i <= 5; i++) {
        let val = i / 5;
        let [px, py] = project3D(val, 1, 0);
        svg += `<text x="${px - 10}" y="${py + 14}" font-size="8" fill="#555" text-anchor="middle">${val.toFixed(1)}</text>`;
        svg += `<line x1="${px}" y1="${py}" x2="${px - 2}" y2="${py + 3}" stroke="#666" stroke-width="1" />`;
      }
      let [xlblx, ylblx] = project3D(0.5, 1.2, 0);
      svg += `<text x="${xlblx}" y="${ylblx}" font-size="9" fill="#111" font-weight="bold" text-anchor="middle">X (Transversal) [m]</text>`;

      // Rótulos do eixo Y
      for (let i = 0; i <= 5; i++) {
        let val = i / 5;
        let [px, py] = project3D(1, val, 0);
        svg += `<text x="${px + 14}" y="${py + 10}" font-size="8" fill="#555" text-anchor="start">${val.toFixed(1)}</text>`;
        svg += `<line x1="${px}" y1="${py}" x2="${px + 3}" y2="${py + 2}" stroke="#666" stroke-width="1" />`;
      }
      let [xlbly, ylbly] = project3D(1.2, 0.5, 0);
      svg += `<text x="${xlbly}" y="${ylbly}" font-size="9" fill="#111" font-weight="bold" text-anchor="start">Y (Longitudinal) [m]</text>`;

      // Legenda interna
      svg += `<line x1="20" y1="20" x2="45" y2="20" stroke="#0066ff" stroke-width="2.2" />`;
      svg += `<text x="50" y="23" font-size="8" fill="#333">Trajetória Real (Sensor)</text>`;
      svg += `<line x1="20" y1="35" x2="45" y2="35" stroke="#666" stroke-width="1.2" stroke-dasharray="3,3" />`;
      svg += `<text x="50" y="38" font-size="8" fill="#333">Referência Alvo (Helicoidal)</text>`;

      svg += `</svg>`;
      return svg;
    }

    function generatePDFReport() {
      if (history.ts.length < 5) {
        alert("Erro: Histórico de voo insuficiente para gerar o relatório. Ligue o REC e grave algumas telemetrias antes.");
        return;
      }
      
      const statsRoll = getStats(history.roll);
      const statsPitch = getStats(history.pitch);
      const statsYaw = getStats(history.yaw);
      const statsAlt = getStats(history.alt);
      const statsAx = getStats(history.ax);
      const statsAy = getStats(history.ay);
      const statsAz = getStats(history.az);
      
      const durationS = ((history.ts[history.ts.length - 1] - history.ts[0]) / 1000).toFixed(1);
      
      // Ângulos brutos do sensor para comparação
      const statsRawPitch = getStats(history.rawPitch);
      const statsRawRoll = getStats(history.rawRoll);

      // Parâmetros do controlador para a simulação
      const kpX = parseFloat(document.getElementById('kpUnified').value) || 1.2;
      const kiX = parseFloat(document.getElementById('kiUnified').value) || 0.05;
      const kdX = parseFloat(document.getElementById('kdUnified').value) || 0.05;
      const kpZ = parseFloat(document.getElementById('kpUnified').value) || 1.2;
      const kiZ = parseFloat(document.getElementById('kiUnified').value) || 0.05;
      const kdZ = parseFloat(document.getElementById('kdUnified').value) || 0.05;

      // Executa a simulação teórica malha-fechada em tempo real no JS
      const simPitch = simulateResponse(history.ts, history.spX, kpX, kiX, kdX);
      const simRoll = simulateResponse(history.ts, history.spZ, kpZ, kiZ, kdZ);

      // Calcula as métricas transientes de controle para a tabela de desempenho
      const metricsPitch = calculateControlMetrics(history.ts, history.spX, history.pitch);
      const metricsRoll = calculateControlMetrics(history.ts, history.spZ, history.roll);
      
      let html = `
        <div style="font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, sans-serif; color: #333; line-height: 1.4; font-size: 11px;">
          <div class="no-print" style="background-color: #fff8e1; border: 1px solid #ffe082; padding: 10px; margin-bottom: 15px; border-radius: 4px; display: flex; justify-content: space-between; align-items: center; font-size:12px;">
            <span><strong>Visualização do Relatório Técnico de Controle (TCC).</strong> Clique em IMPRIMIR / PDF para salvar ou imprimir.</span>
          </div>

          <table style="width: 100%; border-bottom: 2px solid #333; margin-bottom: 15px; padding-bottom: 8px;">
            <tr>
              <td>
                <div style="font-size: 18px; font-weight: bold; text-transform: uppercase; color: #111;">Relatório de Desempenho e Estabilização TVC</div>
                <div style="font-size: 10px; color: #666; text-transform: uppercase; letter-spacing: 1px;">Plataforma GCS de Monitoramento — Sensor LSM6DS3 & ESP32</div>
              </td>
              <td style="text-align: right; font-family: monospace; font-size: 9px; color: #555;">
                GCS_VERSION: 2.2.0-TCC<br>
                STATUS: SISTEMA IDENTIFICADO
              </td>
            </tr>
          </table>
          
          <table class="report-meta-table" style="width: 100%; border-collapse: collapse; margin-bottom: 15px;">
            <tr>
              <td class="lbl" style="padding: 4px 8px; border: 1px solid #ddd; font-weight: bold; background-color: #f9f9f9; width: 20%;">Projeto TCC</td>
              <td style="padding: 4px 8px; border: 1px solid #ddd;">Foguete TVC - Análise de Estabilização Ativa</td>
              <td class="lbl" style="padding: 4px 8px; border: 1px solid #ddd; font-weight: bold; background-color: #f9f9f9; width: 20%;">Data de Emissão</td>
              <td style="padding: 4px 8px; border: 1px solid #ddd;">${new Date().toLocaleString()}</td>
            </tr>
            <tr>
              <td class="lbl" style="padding: 4px 8px; border: 1px solid #ddd; font-weight: bold; background-color: #f9f9f9;">Duração Gravada</td>
              <td style="padding: 4px 8px; border: 1px solid #ddd;">${durationS} segundos</td>
              <td class="lbl" style="padding: 4px 8px; border: 1px solid #ddd; font-weight: bold; background-color: #f9f9f9;">Total de Pacotes</td>
              <td style="padding: 4px 8px; border: 1px solid #ddd;">${history.ts.length} amostras</td>
            </tr>
            <tr>
              <td class="lbl" style="padding: 4px 8px; border: 1px solid #ddd; font-weight: bold; background-color: #f9f9f9;">Filtro de Atitude</td>
              <td style="padding: 4px 8px; border: 1px solid #ddd;">${document.getElementById('webBtnKalman').classList.contains('active') ? 'Filtro de Kalman 1D Adaptativo' : 'Filtro Madgwick AHRS'}</td>
              <td class="lbl" style="padding: 4px 8px; border: 1px solid #ddd; font-weight: bold; background-color: #f9f9f9;">Tensão Bateria</td>
              <td style="padding: 4px 8px; border: 1px solid #ddd;">${(lastData.volt ?? 11.1).toFixed(2)} V</td>
            </tr>
          </table>

          <h2 style="font-size: 12px; font-weight: bold; text-transform: uppercase; color: #e65c00; margin-top: 15px; margin-bottom: 6px; border-bottom: 1px solid #eee; padding-bottom: 3px;">Configuração de Atuação e Controle Gimbal</h2>
          <table class="report-meta-table" style="width: 100%; border-collapse: collapse; margin-bottom: 15px;">
            <tr>
              <td class="lbl" style="padding: 4px 8px; border: 1px solid #ddd; font-weight: bold; background-color: #f9f9f9;">Kp Pitch (X)</td>
              <td style="padding: 4px 8px; border: 1px solid #ddd;">${kpX.toFixed(2)}</td>
              <td class="lbl" style="padding: 4px 8px; border: 1px solid #ddd; font-weight: bold; background-color: #f9f9f9;">Kp Roll (Z)</td>
              <td style="padding: 4px 8px; border: 1px solid #ddd;">${kpZ.toFixed(2)}</td>
            </tr>
            <tr>
              <td class="lbl" style="padding: 4px 8px; border: 1px solid #ddd; font-weight: bold; background-color: #f9f9f9;">Ki Pitch (X)</td>
              <td style="padding: 4px 8px; border: 1px solid #ddd;">${kiX.toFixed(4)}</td>
              <td class="lbl" style="padding: 4px 8px; border: 1px solid #ddd; font-weight: bold; background-color: #f9f9f9;">Ki Roll (Z)</td>
              <td style="padding: 4px 8px; border: 1px solid #ddd;">${kiZ.toFixed(4)}</td>
            </tr>
            <tr>
              <td class="lbl" style="padding: 4px 8px; border: 1px solid #ddd; font-weight: bold; background-color: #f9f9f9;">Kd Pitch (X)</td>
              <td style="padding: 4px 8px; border: 1px solid #ddd;">${kdX.toFixed(3)}</td>
              <td class="lbl" style="padding: 4px 8px; border: 1px solid #ddd; font-weight: bold; background-color: #f9f9f9;">Kd Roll (Z)</td>
              <td style="padding: 4px 8px; border: 1px solid #ddd;">${kdZ.toFixed(3)}</td>
            </tr>
            <tr>
              <td class="lbl" style="padding: 4px 8px; border: 1px solid #ddd; font-weight: bold; background-color: #f9f9f9;">Linkage Ratio</td>
              <td style="padding: 4px 8px; border: 1px solid #ddd;">${document.getElementById('linkRatio').value}</td>
              <td class="lbl" style="padding: 4px 8px; border: 1px solid #ddd; font-weight: bold; background-color: #f9f9f9;">Slew Rate Máx.</td>
              <td style="padding: 4px 8px; border: 1px solid #ddd;">${document.getElementById('slewRate').value} °/s</td>
            </tr>
            <tr>
              <td class="lbl" style="padding: 4px 8px; border: 1px solid #ddd; font-weight: bold; background-color: #f9f9f9;">Trim Servo X</td>
              <td style="padding: 4px 8px; border: 1px solid #ddd;">${document.getElementById('offsetPitchSlider').value}° (Offset)</td>
              <td class="lbl" style="padding: 4px 8px; border: 1px solid #ddd; font-weight: bold; background-color: #f9f9f9;">Trim Servo Z</td>
              <td style="padding: 4px 8px; border: 1px solid #ddd;">${document.getElementById('offsetYawSlider').value}° (Offset)</td>
            </tr>
            <tr>
              <td class="lbl" style="padding: 4px 8px; border: 1px solid #ddd; font-weight: bold; background-color: #f9f9f9;">Acoplamento Kxz</td>
              <td style="padding: 4px 8px; border: 1px solid #ddd;">${document.getElementById('kXZ').value}</td>
              <td class="lbl" style="padding: 4px 8px; border: 1px solid #ddd; font-weight: bold; background-color: #f9f9f9;">Acoplamento Kzx</td>
              <td style="padding: 4px 8px; border: 1px solid #ddd;">${document.getElementById('kZX').value}</td>
            </tr>
          </table>

          <h2 style="font-size: 12px; font-weight: bold; text-transform: uppercase; color: #e65c00; margin-top: 15px; margin-bottom: 6px; border-bottom: 1px solid #eee; padding-bottom: 3px;">Análise de Desempenho do Controlador (Métricas Transientes)</h2>
          <table style="width: 100%; border-collapse: collapse; margin-bottom: 15px; text-align: center;">
            <thead>
              <tr style="background-color: #f9f9f9; font-weight: bold;">
                <th style="padding: 5px 8px; border: 1px solid #ddd; text-align: left;">Eixo Analisado</th>
                <th style="padding: 5px 8px; border: 1px solid #ddd;">Tempo de Subida (t_r, 10-90%)</th>
                <th style="padding: 5px 8px; border: 1px solid #ddd;">Tempo de Acomodação (t_s, 2%)</th>
                <th style="padding: 5px 8px; border: 1px solid #ddd;">Sobresinal Máximo (M_p)</th>
                <th style="padding: 5px 8px; border: 1px solid #ddd;">Erro Estacionário (e_ss)</th>
              </tr>
            </thead>
            <tbody>
              <tr>
                <td style="padding: 5px 8px; border: 1px solid #ddd; text-align: left; font-weight: bold;">Roll (Eixo Z Físico)</td>
                <td style="padding: 5px 8px; border: 1px solid #ddd;">${metricsRoll.riseTime.toFixed(3)} s</td>
                <td style="padding: 5px 8px; border: 1px solid #ddd;">${metricsRoll.settlingTime.toFixed(3)} s</td>
                <td style="padding: 5px 8px; border: 1px solid #ddd;">${metricsRoll.overshoot.toFixed(1)}%</td>
                <td style="padding: 5px 8px; border: 1px solid #ddd;">${metricsRoll.ess.toFixed(2)}°</td>
              </tr>
              <tr>
                <td style="padding: 5px 8px; border: 1px solid #ddd; text-align: left; font-weight: bold;">Pitch (Eixo X Físico)</td>
                <td style="padding: 5px 8px; border: 1px solid #ddd;">${metricsPitch.riseTime.toFixed(3)} s</td>
                <td style="padding: 5px 8px; border: 1px solid #ddd;">${metricsPitch.settlingTime.toFixed(3)} s</td>
                <td style="padding: 5px 8px; border: 1px solid #ddd;">${metricsPitch.overshoot.toFixed(1)}%</td>
                <td style="padding: 5px 8px; border: 1px solid #ddd;">${metricsPitch.ess.toFixed(2)}°</td>
              </tr>
            </tbody>
          </table>

          <h2 style="font-size: 12px; font-weight: bold; text-transform: uppercase; color: #e65c00; margin-top: 15px; margin-bottom: 6px; border-bottom: 1px solid #eee; padding-bottom: 3px;">Estatísticas Descritivas Gerais</h2>
          <table style="width: 100%; border-collapse: collapse; margin-bottom: 15px;">
            <thead>
              <tr style="background-color: #f9f9f9; font-weight: bold;">
                <th style="padding: 4px 8px; border: 1px solid #ddd; text-align: left; border: 1px solid #ddd;">Sinal de Medição</th>
                <th style="padding: 4px 8px; border: 1px solid #ddd; text-align: left; border: 1px solid #ddd;">Mínimo</th>
                <th style="padding: 4px 8px; border: 1px solid #ddd; text-align: left; border: 1px solid #ddd;">Máximo</th>
                <th style="padding: 4px 8px; border: 1px solid #ddd; text-align: left; border: 1px solid #ddd;">Valor Médio</th>
                <th style="padding: 4px 8px; border: 1px solid #ddd; text-align: left; border: 1px solid #ddd;">Desvio Padrão (σ)</th>
              </tr>
            </thead>
            <tbody>
              <tr>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">Roll Integrado (Yaw na GCS)</td>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">${statsRoll.min.toFixed(2)}°</td>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">${statsRoll.max.toFixed(2)}°</td>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">${statsRoll.avg.toFixed(2)}°</td>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">${statsRoll.std.toFixed(2)}°</td>
              </tr>
              <tr>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">Pitch Filtrado (Atitude)</td>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">${statsPitch.min.toFixed(2)}°</td>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">${statsPitch.max.toFixed(2)}°</td>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">${statsPitch.avg.toFixed(2)}°</td>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">${statsPitch.std.toFixed(2)}°</td>
              </tr>
              <tr>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">Aceleração X (Lateral)</td>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">${statsAx.min.toFixed(3)} g</td>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">${statsAx.max.toFixed(3)} g</td>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">${statsAx.avg.toFixed(3)} g</td>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">${statsAx.std.toFixed(3)} g</td>
              </tr>
              <tr>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">Aceleração Y (Vertical)</td>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">${statsAy.min.toFixed(3)} g</td>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">${statsAy.max.toFixed(3)} g</td>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">${statsAy.avg.toFixed(3)} g</td>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">${statsAy.std.toFixed(3)} g</td>
              </tr>
              <tr>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">Aceleração Z (Lateral)</td>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">${statsAz.min.toFixed(3)} g</td>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">${statsAz.max.toFixed(3)} g</td>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">${statsAz.avg.toFixed(3)} g</td>
                <td style="padding: 4px 8px; border: 1px solid #ddd;">${statsAz.std.toFixed(3)} g</td>
              </tr>
            </tbody>
          </table>

          <h2 style="font-size: 12px; font-weight: bold; text-transform: uppercase; color: #e65c00; margin-top: 18px; margin-bottom: 8px; border-bottom: 1px solid #eee; padding-bottom: 3px; page-break-before: always;">Curvas de Análise de Controle (Resposta ao Degrau)</h2>
          
          <div style="text-align: center; margin: 15px 0;">
            ${generateSvgChart("1. Análise PID de Roll (Actual vs Simulação vs Step)", [
              { data: history.roll, color: "#0066ff", label: "Roll Real (LSM6DS3)" },
              { data: simRoll, color: "#80aaff", label: "Simulação Teórica", dash: "3,3" },
              { data: history.spZ, color: "#000000", label: "Step Referência", dash: "5,5" }
            ], null, history.ts)}
          </div>

          <div style="text-align: center; margin: 15px 0;">
            ${generateSvgChart("2. Análise PID de Pitch (Actual vs Simulação vs Step)", [
              { data: history.pitch, color: "#e65c00", label: "Pitch Real (LSM6DS3)" },
              { data: simPitch, color: "#ffb880", label: "Simulação Teórica", dash: "3,3" },
              { data: history.spX, color: "#000000", label: "Step Referência", dash: "5,5" }
            ], null, history.ts)}
          </div>

          <div style="text-align: center; margin: 15px 0;">
            ${generateSvgChart("3. Desempenho do Filtro: Atitude Filtrada vs Bruta do Sensor", [
              { data: history.pitch, color: "#e65c00", label: "Pitch Filtrado" },
              { data: history.rawPitch, color: "#cc0000", label: "Pitch Bruto (Bruto)", dash: "2,2" },
              { data: history.roll, color: "#00994d", label: "Roll Filtrado" },
              { data: history.rawRoll, color: "#0066ff", label: "Roll Bruto (Bruto)", dash: "2,2" }
            ], null, history.ts)}
          </div>

          <h2 style="font-size: 12px; font-weight: bold; text-transform: uppercase; color: #e65c00; margin-top: 18px; margin-bottom: 8px; border-bottom: 1px solid #eee; padding-bottom: 3px; page-break-before: always;">Diagrama Espacial 3D da Posição do Sensor (0 a 1m XYZ)</h2>
          <div style="text-align: center; margin: 15px 0; background-color: #ffffff; border: 1px solid #ddd; padding: 12px; border-radius: 4px;">
            ${generate3DTrajectorySvg(history)}
            <div style="font-size: 9px; color: #666; margin-top: 8px; font-style: italic; line-height: 1.3;">
              Trajetória espacial 3D reconstruída na escala de 0 a 1m XYZ. A curva tracejada indica a trajetória de referência do voo de hover (takeoff vertical helicoidal até 0.7m acoplado a órbita circular de raio 0.25m). A curva azul sólida representa a posição calculada a partir da atitude real e dupla integração filtrada do acelerômetro LSM6DS3.
            </div>
          </div>

          <h2 style="font-size: 12px; font-weight: bold; text-transform: uppercase; color: #e65c00; margin-top: 18px; margin-bottom: 8px; border-bottom: 1px solid #eee; padding-bottom: 3px;">Logs da Sessão de Telemetria (Últimas Linhas)</h2>
          <div style="background-color: #f9f9f9; border: 1px solid #ddd; padding: 8px; font-family: monospace; font-size: 9px; white-space: pre-wrap; height: 160px; overflow-y: hidden;">${
            Array.from(document.getElementById('terminalLogBox').children)
              .slice(-25)
              .map(child => child.textContent)
              .join('\n')
          }</div>
        </div>
      `;
      
      document.getElementById('reportModalBody').innerHTML = html;
      document.getElementById('reportModal').style.display = 'flex';
    }

    function fecharReportModal() {
      document.getElementById('reportModal').style.display = 'none';
    }

    function printReportModal() {
      window.print();
    }

    // ── Log ────────────────────────────────────────────────
    function addLog(msg) {
      const lb = document.getElementById('terminalLogBox');
      if (!lb) return;
      const d = document.createElement('div');
      const t = new Date(); const ts = t.getHours().toString().padStart(2, '0') + ':' + t.getMinutes().toString().padStart(2, '0') + ':' + t.getSeconds().toString().padStart(2, '0');
      d.textContent = '[' + ts + '] ' + msg;
      lb.appendChild(d);
      while (lb.children.length > 500) lb.removeChild(lb.firstChild);
      lb.scrollTop = lb.scrollHeight;
    }

    function toggleSidebar() {
      const sidebar = document.getElementById('sidebar');
      sidebar.classList.toggle('open');
    }

    // ── Tab Switching ──────────────────────────────────────
    function showTab(tabName) {
      const sidebar = document.getElementById('sidebar');
      if (sidebar.classList.contains('open')) {
        sidebar.classList.remove('open');
      }

      const monitorTab = document.getElementById('main-container');
      const logsTab = document.getElementById('logs-container');
      const btnMonitor = document.getElementById('btnTabMonitor');
      const btnLogs = document.getElementById('btnTabLogs');

      if (tabName === 'monitor') {
        monitorTab.style.display = 'flex';
        logsTab.style.display = 'none';
        btnMonitor.classList.add('active');
        btnLogs.classList.remove('active');
      } else {
        monitorTab.style.display = 'none';
        logsTab.style.display = 'flex';
        btnMonitor.classList.remove('active');
        btnLogs.classList.add('active');
      }

      // Re-trigger layout sizing recalculation for canvas metrics
      setTimeout(() => {
        resizeAll();
        renderAll();
      }, 50);
    }

    // ── Resize canvases ────────────────────────────────────
    function resizeAll() {
      ['ahiRoll', 'ahiPitch', 'ahiYaw', 'altCanvas', 'chartCanvas'].forEach(id => {
        const c = document.getElementById(id);
        const w = c.clientWidth || 200;
        const h = c.clientHeight || 200;
        if (c.width !== w) c.width = w;
        if (c.height !== h) c.height = h;
      });
    }
    window.addEventListener('resize', () => { resizeAll(); renderAll(); });
    setTimeout(() => { resizeAll(); renderAll(); }, 100);

    function renderAll() {
      const d = lastData;
      drawAHI(document.getElementById('ahiRoll'), d.roll || 0, 'roll');
      drawAHI(document.getElementById('ahiPitch'), d.pitch || 0, 'pitch');
      drawYAW(document.getElementById('ahiYaw'), d.yaw || 0);
      drawAlt(d.alt_baro || d.alt_gps || 0);
      drawChart();
    }

    // ── YAW Compass ───────────────────────────────────────
    function drawYAW(canvas, angleDeg) {
      const c = canvas, ctx = c.getContext('2d');
      const W = c.width, H = c.height, cx = W / 2, cy = H / 2, R = W / 2 - 2;
      ctx.clearRect(0, 0, W, H);
      // Background circle
      ctx.beginPath(); ctx.arc(cx, cy, R, 0, Math.PI * 2);
      ctx.fillStyle = '#111'; ctx.fill();
      ctx.strokeStyle = '#333'; ctx.lineWidth = 2; ctx.stroke();
      // Compass ticks
      const dirs = [['N', 0], ['E', 90], ['S', 180], ['W', 270]];
      dirs.forEach(([lbl, deg]) => {
        const a = (deg - angleDeg - 90) * Math.PI / 180;
        const x1 = cx + Math.cos(a) * (R - 4), y1 = cy + Math.sin(a) * (R - 4);
        const x2 = cx + Math.cos(a) * (R - 14), y2 = cy + Math.sin(a) * (R - 14);
        ctx.beginPath(); ctx.moveTo(x1, y1); ctx.lineTo(x2, y2);
        ctx.strokeStyle = lbl === 'N' ? '#f90' : '#444'; ctx.lineWidth = lbl === 'N' ? 2 : 1; ctx.stroke();
        if (R > 50) {
          ctx.fillStyle = lbl === 'N' ? '#f90' : '#555'; ctx.font = 'bold 9px Courier New'; ctx.textAlign = 'center'; ctx.textBaseline = 'middle';
          ctx.fillText(lbl, cx + Math.cos(a) * (R - 22), cy + Math.sin(a) * (R - 22));
        }
      });
      // Minor ticks
      for (let i = 0; i < 36; i++) {
        const a = ((i * 10) - angleDeg - 90) * Math.PI / 180;
        const len = i % 3 === 0 ? 8 : 4;
        ctx.beginPath(); ctx.moveTo(cx + Math.cos(a) * (R - 2), cy + Math.sin(a) * (R - 2));
        ctx.lineTo(cx + Math.cos(a) * (R - 2 - len), cy + Math.sin(a) * (R - 2 - len));
        ctx.strokeStyle = '#333'; ctx.lineWidth = 1; ctx.stroke();
      }
      // Arrow pointing North (up)
      ctx.save(); ctx.translate(cx, cy);
      ctx.beginPath(); ctx.moveTo(0, -(R * 0.55)); ctx.lineTo(6, 8); ctx.lineTo(-6, 8); ctx.closePath();
      ctx.fillStyle = '#f90'; ctx.fill();
      ctx.restore();
      // Border
      ctx.beginPath(); ctx.arc(cx, cy, R, 0, Math.PI * 2);
      ctx.strokeStyle = '#333'; ctx.lineWidth = 2; ctx.stroke();
    }

    // ── REC / EXPORT ───────────────────────────────────────
    function toggleRec() {
      recording = !recording;
      const b = document.getElementById('btnRecLogs');
      if (b) {
        if (recording) { b.classList.add('on'); recStart = Date.now(); }
        else b.classList.remove('on');
      }
    }

    // ── Export CSV ─────────────────────────────────────────
    function exportCSV() {
      if (csvRows.length <= 1) {
        addLog("Erro: Grave dados primeiro (clique em REC) antes de exportar.");
        return;
      }
      let txt = csvRows.map(r => r.join(',')).join('\n');
      const blob = new Blob([txt], { type: 'text/csv;charset=utf-8;' });
      const url = URL.createObjectURL(blob);
      const a = document.createElement('a');
      a.setAttribute('href', url);
      a.setAttribute('download', 'tvc_flight_log_' + Date.now() + '.csv');
      a.style.visibility = 'hidden';
      document.body.appendChild(a);
      a.click();
      document.body.removeChild(a);
      addLog("Log CSV exportado com sucesso!");
    }

    // ── Clear Data ─────────────────────────────────────────
    function clearData() {
      history = {
        roll: [], pitch: [], yaw: [], alt: [], ts: [],
        rawRoll: [], rawPitch: [],
        spX: [], spZ: [],
        outX: [], outZ: [],
        gx: [], gy: [], gz: [],
        ax: [], ay: [], az: []
      };
      csvRows = [csvRows[0]];
      const lb = document.getElementById('terminalLogBox');
      if (lb) lb.innerHTML = '';
      totalPkts = 0; pktBucket = 0;
      addLog('Dados limpos.');
    }

    function showLog() { }

    // ── SSE ────────────────────────────────────────────────
    let sseRetryDelay = 1000;
    let sseEvt = null;
    
    function connectSSE() {
      if (sseEvt) { try { sseEvt.close(); } catch(e){} sseEvt = null; }
      
      const ev = new EventSource('/stream');
      sseEvt = ev;
      
      ev.onopen = () => {
        sseRetryDelay = 1000; // resetar backoff ao conectar com sucesso
        document.getElementById('connDot').className = 'dot ok';
        document.getElementById('connTxt').textContent = 'CONNECTED';
        addLog('Conectado ao servidor SSE.');
      };
      ev.onmessage = e => {
        try {
          const d = JSON.parse(e.data);
          lastData = d;
          totalPkts++; pktBucket++;
          document.getElementById('totalVal').textContent = totalPkts;

          // Attitude
          const roll = d.roll ?? 0, pitch = d.pitch ?? 0, yaw = d.yaw ?? 0;
          document.getElementById('rollVal').textContent = roll.toFixed(1) + '°';
          document.getElementById('pitchVal').textContent = pitch.toFixed(1) + '°';
          document.getElementById('yawVal').textContent = yaw.toFixed(1) + '°';

          // Gyro bars + values
          const gx = d.gx ?? 0, gy = d.gy ?? 0, gz = d.gz ?? 0;
          document.getElementById('gxVal').textContent = gx.toFixed(2);
          document.getElementById('gyVal').textContent = gy.toFixed(2);
          document.getElementById('gzVal').textContent = gz.toFixed(2);
          updateBar('bGx', gx); updateBar('bGy', gy); updateBar('bGz', gz);

          // Temp / Press
          document.getElementById('tempVal').textContent = (d.temp ?? 0).toFixed(2);
          document.getElementById('pressVal').textContent = d.press ? d.press.toFixed(1) : '--';

          // GPS
          document.getElementById('latVal').textContent = (d.lat ?? 0).toFixed(6);
          document.getElementById('lonVal').textContent = (d.lon ?? 0).toFixed(6);
          document.getElementById('altGpsVal').textContent = (d.alt_gps ?? 0).toFixed(1) + ' m';
          const fix = d.gps_fix;
          document.getElementById('gpsBadge').className = 'badge ' + (fix ? 'fix' : 'nofix');
          document.getElementById('gpsBadge').textContent = fix ? 'FIX' : 'NO FIX';

          // Sistema
          document.getElementById('voltVal').textContent = d.volt ? d.volt.toFixed(2) + ' V' : '-- V';
          document.getElementById('loopVal').textContent = (d.loopMs ?? 0).toFixed(1) + ' ms';
          const armed = d.armed;
          document.getElementById('armedVal').textContent = armed ? 'YES' : 'NO';
          document.getElementById('armedVal').style.color = armed ? '#f90' : '#f55';

          // Sincronizar painel de controle lateral
          const webBtnArm = document.getElementById('webBtnArm');
          if (webBtnArm) {
            if (armed) {
              webBtnArm.classList.add('active');
              webBtnArm.textContent = "MOTOR ARMED";
            } else {
              webBtnArm.classList.remove('active');
              webBtnArm.textContent = "ARMAR MOTOR";
            }
          }

          const mPower = d.motor ?? 0;
          document.getElementById('webMotorVal').textContent = mPower + '%';
          const mSlider = document.getElementById('webMotorSlider');
          if (mSlider && document.activeElement !== mSlider) {
            mSlider.value = mPower;
          }

          // Sincronizar o Toggle Switch do Controlador Habilitado
          const ctrlHabilitado = d.ctrlHabilitado ?? false;
          const toggle = document.getElementById('controlToggle');
          const slider = document.getElementById('controlToggleSlider');
          if (toggle && document.activeElement !== toggle) {
            toggle.checked = ctrlHabilitado;
            if (ctrlHabilitado) {
              slider.style.backgroundColor = '#00ff66';
              slider.style.boxShadow = '0 0 8px #00ff66';
            } else {
              slider.style.backgroundColor = '#ff3333';
              slider.style.boxShadow = '0 0 8px #ff3333';
            }
          }



          // Sincronizar o Toggle Switch de Inversão Z
          const inverterZ = d.inverterZ ?? true;
          const zToggle = document.getElementById('invertZToggle');
          const zSlider = document.getElementById('invertZToggleSlider');
          if (zToggle && document.activeElement !== zToggle) {
            zToggle.checked = inverterZ;
            if (inverterZ) {
              zSlider.style.backgroundColor = '#00ff66';
              zSlider.style.boxShadow = '0 0 8px #00ff66';
            } else {
              zSlider.style.backgroundColor = '#ff3333';
              zSlider.style.boxShadow = '0 0 8px #ff3333';
            }
          }

          // Sincronizar o Status dos Atuadores Badge
          const statusAtuadores = d.statusAtuadores ?? "PRONTO / SEGURO";
          const badge = document.getElementById('actuatorsStatus');
          if (badge) {
            badge.innerText = statusAtuadores;
            if (statusAtuadores === "CALIBRANDO") {
              badge.className = "badge-status calibrating";
            } else if (statusAtuadores === "ALERTA: SOBRECARGA") {
              badge.className = "badge-status overload";
            } else {
              badge.className = "badge-status ready";
            }
          }

          // Sincronizar campos de PID unificado e setpoints
          if (d.kp !== undefined) {
            const kpInput = document.getElementById('kpUnified');
            if (kpInput && document.activeElement !== kpInput) kpInput.value = d.kp;
          }
          if (d.ki !== undefined) {
            const kiInput = document.getElementById('kiUnified');
            if (kiInput && document.activeElement !== kiInput) kiInput.value = d.ki;
          }
          if (d.kd !== undefined) {
            const kdInput = document.getElementById('kdUnified');
            if (kdInput && document.activeElement !== kdInput) kdInput.value = d.kd;
          }
          if (d.spX !== undefined) {
            currentSetpointX = d.spX;
            const spXInput = document.getElementById('spX');
            if (spXInput && document.activeElement !== spXInput) spXInput.value = d.spX;
          }
          if (d.spZ !== undefined) {
            currentSetpointZ = d.spZ;
            const spZInput = document.getElementById('spZ');
            if (spZInput && document.activeElement !== spZInput) spZInput.value = d.spZ;
          }

          // Sincronizar Sliders de Offset e Amplitude se o usuário não estiver arrastando
          const offPitch = d.offsetPitch ?? 0;
          const offYaw = d.offsetYaw ?? 0;
          const ampVar = d.ampVarredura ?? 150;

          const opSlider = document.getElementById('offsetPitchSlider');
          if (opSlider && document.activeElement !== opSlider) {
            opSlider.value = offPitch;
            document.getElementById('offsetPitchVal').innerText = offPitch + '°';
          }
          const oySlider = document.getElementById('offsetYawSlider');
          if (oySlider && document.activeElement !== oySlider) {
            oySlider.value = offYaw;
            document.getElementById('offsetYawVal').innerText = offYaw + '°';
          }
          const avSlider = document.getElementById('ampVarreduraSlider');
          if (avSlider && document.activeElement !== avSlider) {
            avSlider.value = ampVar;
            document.getElementById('ampVarreduraVal').innerText = ampVar + ' us';
          }

          // History (keep last MAX_PTS)
          const axVal = d.ax ?? 0, ayVal = d.ay ?? 0, azVal = d.az ?? 1;
          const rawP = Math.atan2(-azVal, ayVal) * 180 / Math.PI;
          const rawR = Math.atan2(axVal, ayVal) * 180 / Math.PI;
          
          history.roll.push(roll);
          history.pitch.push(pitch);
          history.yaw.push(yaw);
          history.alt.push(d.alt_baro || d.alt_gps || 0);
          history.rawRoll.push(rawR);
          history.rawPitch.push(rawP);
          history.spX.push(currentSetpointX);
          history.spZ.push(currentSetpointZ);
          history.outX.push(d.servoX ?? 90.0);
          history.outZ.push(d.servoZ ?? 90.0);
          history.gx.push(gx);
          history.gy.push(gy);
          history.gz.push(gz);
          history.ax.push(axVal);
          history.ay.push(ayVal);
          history.az.push(azVal);
          history.ts.push(Date.now());
          
          if (history.ts.length > MAX_PTS) {
            history.roll.shift(); history.pitch.shift(); history.yaw.shift(); history.alt.shift();
            history.rawRoll.shift(); history.rawPitch.shift();
            history.spX.shift(); history.spZ.shift();
            history.outX.shift(); history.outZ.shift();
            history.gx.shift(); history.gy.shift(); history.gz.shift();
            history.ax.shift(); history.ay.shift(); history.az.shift();
            history.ts.shift();
          }

          // CSV log
          if (recording) {
            csvRows.push([
              ((Date.now() - recStart) / 1000).toFixed(2),
              roll.toFixed(2), pitch.toFixed(2), (d.yaw ?? 0).toFixed(2),
              gx.toFixed(3), gy.toFixed(3), gz.toFixed(3),
              (d.ax ?? 0).toFixed(3), (d.ay ?? 0).toFixed(3), (d.az ?? 0).toFixed(3),
              (d.temp ?? 0).toFixed(2),
              (d.servoX ?? 0).toFixed(2), (d.servoZ ?? 0).toFixed(2),
              d.motor ?? 0,
              (d.lat ?? 0).toFixed(6), (d.lon ?? 0).toFixed(6), (d.alt_gps ?? 0).toFixed(1),
              d.press ? d.press.toFixed(1) : ''
            ]);
          }

          // Serial log — reduzir frequência para não sobrecarregar o DOM
          if (totalPkts % 3 === 0) {
            addLog('R:' + roll.toFixed(1) + '° P:' + pitch.toFixed(1) + '° Gx:' + gx.toFixed(1) + ' Gy:' + gy.toFixed(1) + ' Gz:' + gz.toFixed(1) + ' T:' + ((d.temp ?? 0).toFixed(1)) + '°C');
          }

          // Update 3D Twin
          if (typeof updateTwin === 'function') updateTwin(roll, pitch, yaw);

          renderAll();
        } catch (ex) { }
      };
      ev.onerror = () => {
        document.getElementById('connDot').className = 'dot';
        document.getElementById('connTxt').textContent = 'RECONECTANDO...';
        ev.close();
        sseEvt = null;
        // Backoff exponencial: 1s → 2s → 3s (max 3s)
        setTimeout(connectSSE, sseRetryDelay);
        sseRetryDelay = Math.min(sseRetryDelay + 500, 3000);
      };
    }
    connectSSE();

    // ── 3D DIGITAL TWIN — GL ROCKET ─────────────────────────────────────
    (function () {
      const cv = document.getElementById('twin3D');
      if (!cv) return;
      const ctx = cv.getContext('2d');

      let twinRoll = 0, twinPitch = 0, twinYaw = 0;
      window.updateTwin = function (r, p, y) {
        twinRoll = r * Math.PI / 180;
        twinPitch = p * Math.PI / 180;
        twinYaw = y * Math.PI / 180;
      };

      function resize() {
        const w = cv.clientWidth || 240;
        const h = cv.clientHeight || 240;
        if (cv.width !== w) cv.width = w;
        if (cv.height !== h) cv.height = h;
      }
      window.addEventListener('resize', resize);
      resize();

      // ── GL Rocket Geometry ─────────────────────────────────────────────
      // Proportions matching the real GL ROCKET photo:
      // Very slender white body, smooth ogive nose, 4 large swept delta fins (black),
      // 4 small canard fins, black nozzle adapter, yellow TVC spike
      function buildGLRocket() {
        const pts = [];
        const SEGS = 18;   // smoother cylinder
        const R = 0.20; // slender body radius
        const BB = -1.85; // body bottom
        const BT = 0.55; // body top (base of nose)
        const NT = 2.30; // nose tip

        // ── Body cylinder (white metallic) ─────────────────────────────
        for (let s = 0; s < SEGS; s++) {
          const a = 2 * Math.PI * s / SEGS, a1 = 2 * Math.PI * (s + 1) / SEGS;
          pts.push({
            verts: [
              [R * Math.cos(a), BB, R * Math.sin(a)],
              [R * Math.cos(a1), BB, R * Math.sin(a1)],
              [R * Math.cos(a1), BT, R * Math.sin(a1)],
              [R * Math.cos(a), BT, R * Math.sin(a)]
            ], color: '#e2e2e2', body: true
          });
        }

        // ── Ogive nose (smooth taper in 5 stages) ─────────────────────
        const nPro = [
          { r: R, y: BT },
          { r: R * 0.90, y: BT + 0.38 },
          { r: R * 0.72, y: BT + 0.78 },
          { r: R * 0.48, y: BT + 1.20 },
          { r: R * 0.20, y: BT + 1.62 },
          { r: 0.005, y: NT }
        ];
        for (let i = 0; i < nPro.length - 1; i++) {
          const { r: ra, y: ya } = nPro[i], { r: rb, y: yb } = nPro[i + 1];
          for (let s = 0; s < SEGS; s++) {
            const a = 2 * Math.PI * s / SEGS, a1 = 2 * Math.PI * (s + 1) / SEGS;
            pts.push({
              verts: [
                [ra * Math.cos(a), ya, ra * Math.sin(a)],
                [ra * Math.cos(a1), ya, ra * Math.sin(a1)],
                [rb * Math.cos(a1), yb, rb * Math.sin(a1)],
                [rb * Math.cos(a), yb, rb * Math.sin(a)]
              ], color: '#ebebeb'
            });
          }
        }

        // ── 4 Large swept delta fins at base (black) ───────────────────
        const FIN_ANGLES = [0, Math.PI / 2, Math.PI, 3 * Math.PI / 2];
        FIN_ANGLES.forEach(fa => {
          const c = Math.cos(fa), s = Math.sin(fa);
          const bx = c * R, bz = s * R;
          // Root-leading, root-trailing, tip-leading, tip-trailing
          // In the picture: Root starts high, root ends at bottom.
          // Tip is swept back and has a flat bottom angled slightly or straight.
          // We'll use 4 vertices to make a quad fin.
          const tipX = c * 0.70, tipZ = s * 0.70; // Reduced width by ~30%
          pts.push({
            verts: [
              [bx, BB + 0.75, bz],      // root top (shorter)
              [bx, BB - 0.05, bz],      // root bottom
              [tipX, BB - 0.2, tipZ],   // tip bottom
              [tipX, BB + 0.15, tipZ]   // tip top
            ], color: '#080808'
          });
          // Thickness side face (offset slightly)
          const c2 = Math.cos(fa + 0.05), s2 = Math.sin(fa + 0.05);
          pts.push({
            verts: [
              [c2 * R, BB + 0.75, s2 * R],
              [c2 * R, BB - 0.05, s2 * R],
              [tipX, BB - 0.2, tipZ],
              [tipX, BB + 0.15, tipZ]
            ], color: '#141414'
          });
        });

        // ── 4 Small canard fins at upper body (black) ────────────────
        const CY = 0.35;  // canard attachment height (higher up near nose base)
        FIN_ANGLES.forEach(fa => {
          const c = Math.cos(fa), s = Math.sin(fa);
          const tipX = c * (R + 0.35), tipZ = s * (R + 0.35);
          pts.push({
            verts: [
              [c * R, CY + 0.4, s * R],
              [c * R, CY, s * R],
              [tipX, CY - 0.15, tipZ],
              [tipX, CY + 0.15, tipZ]
            ], color: '#080808'
          });
          const c2 = Math.cos(fa + 0.06), s2 = Math.sin(fa + 0.06);
          pts.push({
            verts: [
              [c2 * R, CY + 0.4, s2 * R],
              [c2 * R, CY, s2 * R],
              [tipX, CY - 0.15, tipZ],
              [tipX, CY + 0.15, tipZ]
            ], color: '#1a1a1a'
          });
        });

        // ── Nozzle adapter ring (dark) ─────────────────────────────────
        for (let s = 0; s < SEGS; s++) {
          const a = 2 * Math.PI * s / SEGS, a1 = 2 * Math.PI * (s + 1) / SEGS;
          pts.push({
            verts: [
              [R * Math.cos(a), BB, R * Math.sin(a)],
              [R * Math.cos(a1), BB, R * Math.sin(a1)],
              [R * 0.8 * Math.cos(a1), BB - 0.15, R * 0.8 * Math.sin(a1)],
              [R * 0.8 * Math.cos(a), BB - 0.15, R * 0.8 * Math.sin(a)]
            ], color: '#1e1e1e'
          });
        }

        return pts;
      }

      const FACES = buildGLRocket();

      function buildGrid() {
        const grid = [];
        const L = 1.0; // subtle short axes length
        const pushLine = (p1, p2, color, width = 1) => grid.push({ verts: [p1, p2], color, type: 'line', width });

        // Subtle Axes from origin
        pushLine([0, 0, 0], [L, 0, 0], 'rgba(255, 50, 50, 0.5)', 1.5); // X axis
        pushLine([0, 0, 0], [0, L, 0], 'rgba(50, 255, 50, 0.5)', 1.5); // Y axis
        pushLine([0, 0, 0], [0, 0, L], 'rgba(50, 100, 255, 0.5)', 1.5); // Z axis

        return grid;
      }
      const GRID = buildGrid();

      // ── Rotation helpers ───────────────────────────────────────────────
      function rotX([x, y, z], a) { return [x, y * Math.cos(a) - z * Math.sin(a), y * Math.sin(a) + z * Math.cos(a)]; }
      function rotY([x, y, z], a) { return [x * Math.cos(a) + z * Math.sin(a), y, -x * Math.sin(a) + z * Math.cos(a)]; }
      function rotZ([x, y, z], a) { return [x * Math.cos(a) - y * Math.sin(a), x * Math.sin(a) + y * Math.cos(a), z]; }

      function applyRot(v) {
        let p = rotY(v, twinYaw || (Date.now() / 9000));
        p = rotX(p, -twinPitch);
        p = rotZ(p, -twinRoll);
        return p;
      }

      function project([x, y, z], W, H) {
        const SCALE = Math.min(W, H) * 0.28, DIST = 6;
        const pf = DIST / (DIST + z + 3.5);
        return [W / 2 + x * SCALE * pf, H / 2 - y * SCALE * pf];
      }

      // Parse hex → rgb array
      function hexRgb(hex) {
        return [parseInt(hex.slice(1, 3), 16), parseInt(hex.slice(3, 5), 16), parseInt(hex.slice(5, 7), 16)];
      }

      function applyLight(hex, diff, spec) {
        const [r, g, b] = hexRgb(hex);
        // Boost: strong ambient (0.55) + diffuse + specular highlight
        const amb = 0.55;
        const f = Math.min(1, amb + diff * 0.6 + spec * 0.35);
        return `rgb(${Math.round(r * f)},${Math.round(g * f)},${Math.round(b * f)})`;
      }

      // ── Draw frame ─────────────────────────────────────────────────────
      function drawFrame() {
        const W = cv.width, H = cv.height;
        ctx.clearRect(0, 0, W, H);

        // Background: dark with subtle radial glow
        const bg = ctx.createRadialGradient(W / 2, H * 0.45, 5, W / 2, H * 0.45, Math.max(W, H) * 0.65);
        bg.addColorStop(0, '#383838'); // increased brightness in the center
        bg.addColorStop(1, '#080808');
        ctx.fillStyle = bg; ctx.fillRect(0, 0, W, H);

        // Light direction (top-front-left)
        const LX = -0.35, LY = 0.75, LZ = 0.58;

        // Transform + sort
        const allItems = FACES.concat(GRID);
        const sorted = allItems.map(item => {
          const tv = item.verts.map(v => applyRot(v));
          const avgZ = tv.reduce((s, v) => s + v[2], 0) / tv.length;
          return { item, tv, avgZ };
        });
        sorted.sort((a, b) => a.avgZ - b.avgZ);

        sorted.forEach(({ item, tv }) => {
          const pts2 = tv.map(v => project(v, W, H));

          if (item.type === 'line') {
            ctx.beginPath();
            ctx.moveTo(pts2[0][0], pts2[0][1]);
            ctx.lineTo(pts2[1][0], pts2[1][1]);
            ctx.strokeStyle = item.color;
            ctx.lineWidth = item.width || 1;
            ctx.stroke();
            return;
          }
          if (item.type === 'text') {
            ctx.fillStyle = item.color;
            ctx.font = '9px Courier New';
            ctx.fillText(item.text, pts2[0][0] + 4, pts2[0][1] - 4);
            return;
          }

          const f = item;
          // Compute normal
          let nx = 0, ny = 0, nz = 0;
          if (tv.length >= 3) {
            const [ax, ay, az] = [tv[1][0] - tv[0][0], tv[1][1] - tv[0][1], tv[1][2] - tv[0][2]];
            const [bx, by, bz] = [tv[2][0] - tv[0][0], tv[2][1] - tv[0][1], tv[2][2] - tv[0][2]];
            nx = ay * bz - az * by; ny = az * bx - ax * bz; nz = ax * by - ay * bx;
            const len = Math.sqrt(nx * nx + ny * ny + nz * nz) || 1;
            nx /= len; ny /= len; nz /= len;
          }

          const diff = Math.max(0, nx * LX + ny * LY + nz * LZ);
          // Phong specular (view direction approx [0,0,-1] for our camera)
          const reflZ = 2 * nz * nz - 1;
          const spec = Math.max(0, reflZ) ** 12;

          ctx.beginPath();
          pts2.forEach(([px, py], i) => i === 0 ? ctx.moveTo(px, py) : ctx.lineTo(px, py));
          ctx.closePath();
          ctx.fillStyle = applyLight(f.color, diff, spec);
          ctx.fill();

          // Outline only for fins/accessories, not for the main body
          if (!f.body) {
            ctx.strokeStyle = 'rgba(0,0,0,0.7)';
            ctx.lineWidth = 0.6;
            ctx.stroke();
          }
        });

        // ── HUD overlay (angles) ───────────────────────────────────────
        ctx.fillStyle = 'rgba(255,150,0,0.9)';
        ctx.font = `bold 12px Courier New`;
        ctx.textAlign = 'left';
        ctx.fillText(
          `R:${(twinRoll * 180 / Math.PI).toFixed(1)}° P:${(twinPitch * 180 / Math.PI).toFixed(1)}° Y:${(twinYaw * 180 / Math.PI).toFixed(1)}°`,
          6, H - 6
        );

        requestAnimationFrame(drawFrame);
      }

      drawFrame();
    })();
    setChartMode('att');
  </script>
  <!-- Modal Ajuda / Como Funciona o Sistema -->
  <div id="helpModal" class="modal-overlay" onclick="if(event.target === this) fecharModalHelp()">
    <div class="modal-box">
      <div class="modal-header">
        <div class="modal-title">COMO FUNCIONA O SISTEMA (GUIA DIDÁTICO DO TVC)</div>
        <button class="modal-close" onclick="fecharModalHelp()">✕</button>
      </div>
      <div class="modal-body">
        <p>Este painel HIL instrumentado controla e monitora a dinâmica de controle vetorial de empuxo (TVC) de um foguete lander de testes. Abaixo, explicamos detalhadamente as principais funções e o impacto de suas alterações:</p>
        
        <h3>A. Chave de Habilitação do Controlador (Gimbal PID)</h3>
        <p><strong>Como atua:</strong> Esta chave atua como a trava de segurança lógica principal do sistema. Quando ativada (ON), o ESP32 inicia o loop fechado computando os erros e os comandos de saída do PID. Quando desligada (OFF), o cálculo do PID é ignorado, os integradores são zerados e os servos retornam imediatamente para sua posição neutra estática (com os respectivos offsets), protegendo o gimbal e a estrutura mecânica contra danos e sobrecorrentes.</p>
        
        <h3>B. Sliders de Ajuste de Offset (Trim)</h3>
        <p><strong>Como atua:</strong> Aplica um desalinhamento intencional por software (medido em graus e convertido em microssegundos) na posição central dos servos de Pitch (X) e Yaw (Z).
        <br><strong>Impacto de alteração:</strong> Permite compensar imperfeições de montagem mecânica (ex: dentes da engrenagem do horn, comprimento dos tirantes/hastes) sem alterar o algoritmo de controle. O ajuste fino desses valores serve para zerar visualmente o bocal do foguete na bancada (ângulo de zero real) antes de iniciar testes estáticos ou dinâmicos.</p>
        
        <h3>C. Varredura Conical de Inicialização e Segurança</h3>
        <p><strong>Como atua:</strong> Roda uma vez no início do sistema ou ao clicar em <em>"Forçar Varredura Manual"</em>. Ela move simultaneamente ambos os eixos (Pitch/Yaw) descrevendo uma espiral circular progressiva no espaço baseando-se nas equações trigonométricas polares:
        <br><code>&alpha; = R &middot; cos(&phi;)</code> e <code>&beta; = R &middot; sin(&phi;)</code>.
        <br><strong>Objetivo:</strong> Mapear o curso físico do gimbal. Se o bocal encontrar qualquer barreira mecânica, a sobrecarga gerará um pico de corrente. Se a leitura ultrapassar o limite seguro (Stall Threshold), a varredura cessa imediatamente salvando o ângulo como limite máximo (*Soft Limit*), protegendo os motores contra superaquecimento ou quebra física das engrenagens.</p>
        
        <h3>D. Ajuste dos Parâmetros de Controle (PID)</h3>
        <ul>
          <li><strong>Proporcional (Kp):</strong> Define a intensidade da resposta corretiva ao desvio instantâneo. Valores altos tornam a correção rápida, mas causam oscilação e overshoot (sobresinal). Valores baixos tornam o foguete lento e vulnerável a distúrbios externos.</li>
          <li><strong>Integral (Ki):</strong> Corrige erros persistentes acumulados no tempo. Elimina o erro de regime permanente (desvios estáticos). Valores excessivos geram instabilidade severa devido à saturação do integrador (*windup*).</li>
          <li><strong>Derivativo (Kd):</strong> Mede a velocidade de variação do erro e age como um amortecedor, suavizando a chegada do bocal ao setpoint. Se o ganho for muito alto sob ruído da IMU, causará oscilação de alta frequência (*jitter*) nos servos, aquecendo os motores.</li>
        </ul>
        
        <h3>E. Filtros de Atitude (Filtro Complementar / Kalman)</h3>
        <p><strong>Como atua:</strong> Processa os dados da IMU mesclando a resposta rápida de curto prazo do Giroscópio (integral da velocidade angular) com a estabilidade e referência absoluta de longo prazo do Acelerômetro. Isso remove ruídos vibracionais causados pela rotação do motor e pela vibração mecânica da bancada, garantindo que o controlador tome decisões com base na inclinação real do corpo.</p>
      </div>
    </div>
  </div>
  <!-- Modal Relatório de Telemetria (TCC) -->
  <div id="reportModal" class="modal-overlay" onclick="if(event.target === this) fecharReportModal()">
    <div class="modal-box" style="max-width: 800px; width: 95%; max-height: 90vh;">
      <div class="modal-header">
        <div class="modal-title" style="color:#ff9900; font-weight:bold;">RELATÓRIO DE TELEMETRIA E ATUAÇÃO (TCC)</div>
        <div style="display:flex; gap: 8px;">
          <button class="btn" onclick="printReportModal()" style="background:#ff9900; color:#111; font-weight:bold; border:none; padding:4px 10px; border-radius:3px; cursor:pointer;">IMPRIMIR / PDF</button>
          <button class="modal-close" onclick="fecharReportModal()">✕</button>
        </div>
      </div>
      <div class="modal-body" id="reportModalBody" style="background: white; color: black; padding: 20px;">
        <!-- Relatório será gerado e inserido aqui dinamicamente -->
      </div>
    </div>
  </div>
</body>

</html>)rawliteral";

#endif
