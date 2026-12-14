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
        lab.style.display = 'flex';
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
        <div style="overflow-y:auto;">
            <div class="sidebar-brand">
                <div class="logo-mark">DS</div>
                <div class="brand-text">
                    <span class="brand-title">DSA Studio</span>
                    <span class="brand-sub">CS 201 Interactive</span>
                </div>
            </div>

            <div class="nav-section">
                <div class="nav-section-title">Data Structures</div>
                <a href="GUI.html" class="sidebar-link ${activePage === 'll' ? 'active' : ''}">
                    <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M10 13a5 5 0 0 0 7.54.54l3-3a5 5 0 0 0-7.07-7.07l-1.72 1.71"></path><path d="M14 11a5 5 0 0 0-7.54-.54l-3 3a5 5 0 0 0 7.07 7.07l1.71-1.71"></path></svg>
                    Linked List
                </a>
                <a href="stack.html" class="sidebar-link ${activePage === 'stack' ? 'active' : ''}">
                    <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><polygon points="12 2 2 7 12 12 22 7 12 2"></polygon><polyline points="2 17 12 22 22 17"></polyline><polyline points="2 12 12 17 22 12"></polyline></svg>
                    Stack (Array)
                </a>
                <a href="queue.html" class="sidebar-link ${activePage === 'queue' ? 'active' : ''}">
                    <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><line x1="5" y1="12" x2="19" y2="12"></line><polyline points="12 5 19 12 12 19"></polyline></svg>
                    Queue (Array)
                </a>
                <a href="tree.html" class="sidebar-link ${activePage === 'tree' ? 'active' : ''}">
                    <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><circle cx="12" cy="5" r="3"></circle><circle cx="6" cy="19" r="3"></circle><circle cx="18" cy="19" r="3"></circle><line x1="10.5" y1="7.5" x2="7.5" y2="16.5"></line><line x1="13.5" y1="7.5" x2="16.5" y2="16.5"></line></svg>
                    Binary Search Tree
                </a>
            </div>

            <div class="nav-section">
                <div class="nav-section-title">Algorithms</div>
                <a href="algorithms.html?tab=search" class="sidebar-link ${activePage === 'algo' && algoTab === 'search' ? 'active' : ''}">
                    <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><circle cx="11" cy="11" r="8"></circle><line x1="21" y1="21" x2="16.65" y2="16.65"></line></svg>
                    Searching
                </a>
                <a href="algorithms.html?tab=sort" class="sidebar-link ${activePage === 'algo' && algoTab === 'sort' ? 'active' : ''}">
                    <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><line x1="18" y1="20" x2="18" y2="10"></line><line x1="12" y1="20" x2="12" y2="4"></line><line x1="6" y1="20" x2="6" y2="14"></line></svg>
                    Sorting (Bubble/Select)
                </a>
                <a href="algorithms.html?tab=hash" class="sidebar-link ${activePage === 'algo' && algoTab === 'hash' ? 'active' : ''}">
                    <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><line x1="4" y1="9" x2="20" y2="9"></line><line x1="4" y1="15" x2="20" y2="15"></line><line x1="10" y1="3" x2="8" y2="21"></line><line x1="16" y1="3" x2="14" y2="21"></line></svg>
                    Hashing & Collisions
                </a>
                <a href="algorithms.html?tab=graph" class="sidebar-link ${activePage === 'algo' && algoTab === 'graph' ? 'active' : ''}">
                    <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><circle cx="5" cy="12" r="3"></circle><circle cx="19" cy="6" r="3"></circle><circle cx="19" cy="18" r="3"></circle><line x1="7.7" y1="10.8" x2="16.3" y2="7.2"></line><line x1="7.7" y1="13.2" x2="16.3" y2="16.8"></line></svg>
                    Graphs & Dijkstra
                </a>
            </div>
        </div>

        <div class="sidebar-footer">
            <div style="background:var(--bg-subtle); padding:10px 12px; border-radius:8px; font-size:11px; color:var(--text-secondary); display:flex; flex-direction:column; gap:5px; font-family:'JetBrains Mono', monospace;">
                <div style="font-weight:700; color:var(--text-primary); margin-bottom:2px;">Complexity Guide</div>
                <div style="display:flex; justify-content:space-between;"><span>O(1)</span><span style="color:var(--success); font-weight:600;">Constant</span></div>
                <div style="display:flex; justify-content:space-between;"><span>O(log n)</span><span style="color:var(--accent); font-weight:600;">Logarithmic</span></div>
                <div style="display:flex; justify-content:space-between;"><span>O(n)</span><span style="color:var(--warning); font-weight:600;">Linear</span></div>
                <div style="display:flex; justify-content:space-between;"><span>O(n²)</span><span style="color:var(--danger); font-weight:600;">Quadratic</span></div>
            </div>

            <button class="theme-toggle-btn" onclick="toggleThemePanel(event)">
                <span>Appearance & Themes</span>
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