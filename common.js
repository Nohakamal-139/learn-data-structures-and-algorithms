(function initTheme() {
    const savedTheme = localStorage.getItem('dsa_theme') || 'light';
    const savedAccent = localStorage.getItem('dsa_accent') || 'cobalt';
    document.documentElement.setAttribute('data-theme', savedTheme);
    document.documentElement.setAttribute('data-accent', savedAccent);
})();

document.addEventListener('DOMContentLoaded', () => {
    syncThemePanelUI();
});

function toggleThemePanel(event) {
    event.stopPropagation();
    const panel = document.getElementById('themePanel');
    if (panel) panel.classList.toggle('open');
}

function setTheme(themeName) {
    document.documentElement.setAttribute('data-theme', themeName);
    localStorage.setItem('dsa_theme', themeName);
    syncThemePanelUI();
}

function setAccent(accentName) {
    document.documentElement.setAttribute('data-accent', accentName);
    localStorage.setItem('dsa_accent', accentName);
    syncThemePanelUI();
}

function syncThemePanelUI() {
    const currentTheme = document.documentElement.getAttribute('data-theme');
    const currentAccent = document.documentElement.getAttribute('data-accent');

    document.querySelectorAll('.theme-option').forEach(btn => {
        btn.classList.toggle('active', btn.dataset.theme === currentTheme);
    });
    document.querySelectorAll('.accent-swatch').forEach(sw => {
        sw.classList.toggle('active', sw.dataset.accent === currentAccent);
    });
}

document.addEventListener('click', (e) => {
    const panel = document.getElementById('themePanel');
    if (panel && !panel.contains(e.target) && !e.target.closest('.theme-toggle-btn')) {
        panel.classList.remove('open');
    }
    const popover = document.getElementById('nodePopover');
    if (popover && !popover.contains(e.target) && !e.target.closest('.clickable-node')) {
        popover.classList.remove('open');
    }
});

// ==================== VIEW MODE SWITCHER ====================
function switchViewMode(mode) {
    const lab = document.getElementById('labView');
    const guide = document.getElementById('guideView');
    const btnLab = document.getElementById('btnModeLab');
    const btnGuide = document.getElementById('btnModeGuide');

    if (mode === 'lab') {
        lab.style.display = '';
        guide.classList.remove('active');
        btnLab.classList.add('active');
        btnGuide.classList.remove('active');
    } else {
        lab.style.display = 'none';
        guide.classList.add('active');
        btnLab.classList.remove('active');
        btnGuide.classList.add('active');
    }
}

// ==================== SILENT C++ BACKEND BRIDGE ====================
const CPP_SERVER_URL = "http://localhost:8080";

async function callCppBackend(endpoint) {
    try {
        const res = await fetch(`${CPP_SERVER_URL}${endpoint}`);
        if (res.ok) return await res.json();
    } catch (e) {
        // Silent standalone fallback
    }
    return null;
}

const delay = ms => new Promise(res => setTimeout(res, ms));

function buildSidebarHTML(activePage) {
    const urlParams = new URLSearchParams(window.location.search);
    const algoTab = urlParams.get('tab') || 'search';

    return `
        <div class="topbar-left">
            <div class="sidebar-brand">
                <div class="logo-mark">DS</div>
                <div class="brand-text">
                    <span class="brand-title">DSA Studio</span>
                    <span class="brand-sub">Interactive Visualizer</span>
                </div>
            </div>

            <nav class="topbar-nav">
                <div class="nav-group">
                    <span class="nav-group-label">Structures</span>
                    <a href="GUI.html" class="sidebar-link ${activePage === 'll' ? 'active' : ''}">Linked List</a>
                    <a href="stack.html" class="sidebar-link ${activePage === 'stack' ? 'active' : ''}">Stack</a>
                    <a href="queue.html" class="sidebar-link ${activePage === 'queue' ? 'active' : ''}">Queue</a>
                    <a href="tree.html" class="sidebar-link ${activePage === 'tree' ? 'active' : ''}">BST Tree</a>
                    <a href="map.html" class="sidebar-link ${activePage === 'map' ? 'active' : ''}">Map (STL)</a>
                    <a href="set.html" class="sidebar-link ${activePage === 'set' ? 'active' : ''}">Set (STL)</a>
                </div>
                <div class="nav-divider"></div>
                <div class="nav-group">
                    <span class="nav-group-label">Algorithms</span>
                    <a href="algorithms.html?tab=search" class="sidebar-link ${activePage === 'algo' && algoTab === 'search' ? 'active' : ''}">Search</a>
                    <a href="algorithms.html?tab=sort" class="sidebar-link ${activePage === 'algo' && algoTab === 'sort' ? 'active' : ''}">Sort</a>
                    <a href="algorithms.html?tab=hash" class="sidebar-link ${activePage === 'algo' && algoTab === 'hash' ? 'active' : ''}">Hash</a>
                    <a href="algorithms.html?tab=graph" class="sidebar-link ${activePage === 'algo' && algoTab === 'graph' ? 'active' : ''}">Dijkstra</a>
                </div>
            </nav>
        </div>

        <div class="sidebar-footer">
            <div class="complexity-pill-mini" title="Big-O Guide">
                <span style="color:var(--success);font-weight:700;">O(1)</span>
                <span style="color:var(--accent);font-weight:700;">O(log n)</span>
                <span style="color:var(--warning);font-weight:700;">O(n)</span>
                <span style="color:var(--danger);font-weight:700;">O(n²)</span>
            </div>

            <button class="theme-toggle-btn" onclick="toggleThemePanel(event)">
                <span>Themes</span>
                <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><circle cx="12" cy="12" r="5"></circle><path d="M12 1v2M12 21v2M4.22 4.22l1.42 1.42M18.36 18.36l1.42 1.42M1 12h2M21 12h2M4.22 19.78l1.42-1.42M18.36 5.64l1.42-1.42"></path></svg>
            </button>

            <!-- نافذة اختيار الثيمات والبالتة الموسعة -->
            <div class="theme-panel" id="themePanel">
                <div>
                    <div class="theme-section-title">Themes (السمات)</div>
                    <div class="theme-grid">
                        <button class="theme-option" data-theme="dark" onclick="setTheme('dark')">Obsidian Dark</button>
                        <button class="theme-option" data-theme="black" onclick="setTheme('black')">Pure Black</button>
                        <button class="theme-option" data-theme="midnight" onclick="setTheme('midnight')">Midnight Navy</button>
                        <button class="theme-option" data-theme="violet" onclick="setTheme('violet')">Cyber Violet</button>
                        <button class="theme-option" data-theme="light" onclick="setTheme('light')">Crisp Light</button>
                        <button class="theme-option" data-theme="latte" onclick="setTheme('latte')">Warm Latte</button>
                        <button class="theme-option" data-theme="sage" onclick="setTheme('sage')">Soft Sage</button>
                    </div>
                </div>
                <div>
                    <div class="theme-section-title">Accent Colors (الألوان)</div>
                    <div class="accent-row">
                        <button class="accent-swatch" data-accent="terracotta" style="background:#c2410c;" onclick="setAccent('terracotta')" title="Terracotta"></button>
                        <button class="accent-swatch" data-accent="cobalt" style="background:#2563eb;" onclick="setAccent('cobalt')" title="Cobalt"></button>
                        <button class="accent-swatch" data-accent="emerald" style="background:#0f766e;" onclick="setAccent('emerald')" title="Emerald"></button>
                        <button class="accent-swatch" data-accent="plum" style="background:#7c3aed;" onclick="setAccent('plum')" title="Plum"></button>
                        <button class="accent-swatch" data-accent="cyan" style="background:#06b6d4;" onclick="setAccent('cyan')" title="Cyan"></button>
                        <button class="accent-swatch" data-accent="rose" style="background:#f43f5e;" onclick="setAccent('rose')" title="Rose"></button>
                        <button class="accent-swatch" data-accent="amber" style="background:#f59e0b;" onclick="setAccent('amber')" title="Amber"></button>
                        <button class="accent-swatch" data-accent="charcoal" style="background:#334155;" onclick="setAccent('charcoal')" title="Charcoal"></button>
                    </div>
                </div>
            </div>
        </div>
    `;
}

// ==================== LIVE C++ LINE HIGHLIGHT & STEP HISTORY PLAYER ====================
function renderHighlightedCpp(elementId, codeStr, activeLine = -1) {
    const el = document.getElementById(elementId);
    if (!el) return;
    if (!codeStr) { el.textContent = ''; return; }
    const escapeHtml = s => s.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');
    const lines = codeStr.split('\n');
    el.innerHTML = lines.map((line, idx) => {
        const cls = idx === activeLine ? 'code-line active' : 'code-line';
        return `<span class="${cls}">${escapeHtml(line) || ' '}</span>`;
    }).join('');
}

function buildStepToolbarHTML(prefix = '') {
    const p = prefix ? prefix + '-' : '';
    return `
        <div class="step-toolbar">
            <div class="step-complexity-pill">
                <span class="step-dot"></span>
                <span id="${p}stepDesc">Ready — run an operation to watch live steps</span>
            </div>
            <div class="step-replay-controls">
                <button class="step-nav-btn" id="${p}btnStepPrev" onclick="stepPlayerStep(-1, '${prefix}')" disabled title="Previous Step">◀</button>
                <span id="${p}stepCounter">Step 0 / 0</span>
                <button class="step-nav-btn" id="${p}btnStepNext" onclick="stepPlayerStep(1, '${prefix}')" disabled title="Next Step">▶</button>
                <button class="step-nav-btn" id="${p}btnStepReplay" onclick="stepPlayerReplay('${prefix}')" disabled title="Replay Operation">↻</button>
            </div>
        </div>
    `;
}

function buildStageHudHTML(prefix = '', defaultBigO = 'O(1)') {
    const p = prefix ? prefix + '-' : '';
    return `
        <div class="stage-complexity-hud" id="${p}stageHud">
            <span>Complexity:</span>
            <span class="hud-bigo" id="${p}stepBigOTag">${defaultBigO}</span>
            <span>•</span>
            <span class="hud-ops" id="${p}stepOpsTag">0 ops</span>
        </div>
    `;
}

window._stepPlayers = window._stepPlayers || {};

class StepHistoryPlayer {
    constructor(prefix = '', onApplyStep = () => {}, onDone = () => {}) {
        this.prefix = prefix;
        this.onApplyStep = onApplyStep;
        this.onDone = onDone;
        this.steps = [];
        this.index = -1;
        this.isPlaying = false;
        window._stepPlayers[prefix] = this;
    }

    _el(id) {
        const p = this.prefix ? this.prefix + '-' : '';
        return document.getElementById(p + id);
    }

    _syncUI() {
        const canStep = !this.isPlaying && this.steps.length > 0;
        const prevBtn = this._el('btnStepPrev');
        const nextBtn = this._el('btnStepNext');
        const replayBtn = this._el('btnStepReplay');
        const counter = this._el('stepCounter');
        if (prevBtn) prevBtn.disabled = !canStep || this.index <= 0;
        if (nextBtn) nextBtn.disabled = !canStep || this.index >= this.steps.length - 1;
        if (replayBtn) replayBtn.disabled = !canStep;
        if (counter) counter.innerText = this.steps.length > 0 ? `Step ${this.index + 1} / ${this.steps.length}` : 'Step 0 / 0';
    }

    apply(idx) {
        if (idx < 0 || idx >= this.steps.length) return;
        this.index = idx;
        const s = this.steps[idx];
        const desc = this._el('stepDesc');
        const ops = this._el('stepOpsTag');
        const bigO = this._el('stepBigOTag');
        if (desc && s.desc !== undefined) desc.innerText = s.desc;
        if (ops && s.ops !== undefined) ops.innerText = `${s.ops} ${s.ops === 1 ? 'op' : 'ops'}`;
        if (bigO && s.bigO !== undefined) bigO.innerText = s.bigO;
        this.onApplyStep(s, idx, this.steps.length);
        this._syncUI();
    }

    async play(steps, stepDelayMs = 600) {
        if (!steps || steps.length === 0) return;
        this.steps = steps;
        this.isPlaying = true;
        this._syncUI();
        for (let i = 0; i < this.steps.length; i++) {
            this.apply(i);
            const ms = typeof stepDelayMs === 'function' ? stepDelayMs(this.steps[i], i) : stepDelayMs;
            if (i < this.steps.length - 1) await delay(ms);
        }
        this.isPlaying = false;
        this._syncUI();
        this.onDone();
    }

    step(delta) {
        if (this.isPlaying || this.steps.length === 0) return;
        this.apply(this.index + delta);
    }

    replay(stepDelayMs = 600) {
        if (this.isPlaying || this.steps.length === 0) return;
        this.play([...this.steps], stepDelayMs);
    }

    reset(msg = 'Ready — run an operation to watch live steps', bigO = 'O(1)') {
        this.steps = [];
        this.index = -1;
        this.isPlaying = false;
        const desc = this._el('stepDesc');
        const ops = this._el('stepOpsTag');
        const bigOEl = this._el('stepBigOTag');
        if (desc) desc.innerText = msg;
        if (ops) ops.innerText = '0 ops';
        if (bigOEl) bigOEl.innerText = bigO;
        this._syncUI();
    }
}

function stepPlayerStep(delta, prefix = '') {
    const p = window._stepPlayers[prefix];
    if (p) p.step(delta);
}

function stepPlayerReplay(prefix = '') {
    const p = window._stepPlayers[prefix];
    if (p) p.replay();
}