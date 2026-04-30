// content.js - Script d'injection sur les pages web

// Obtenir l'état du dark mode au chargement
chrome.runtime.sendMessage({action: 'getDarkModeStatus'}, (response) => {
    if (response && response.enabled) {
        applyDarkMode(true);
    }
});

// Écouter les messages du background script
chrome.runtime.onMessage.addListener((request, sender, sendResponse) => {
    if (request.action === 'applyDarkMode') {
        applyDarkMode(request.enabled);
        sendResponse({status: 'applied'});
    }
});

// Fonction pour appliquer le dark mode
function applyDarkMode(enabled) {
    const style = document.getElementById('dark-mode-style');
    
    if (enabled) {
        if (!style) {
            // Créer le style dark mode
            const darkModeStyle = document.createElement('style');
            darkModeStyle.id = 'dark-mode-style';
            darkModeStyle.textContent = `
                /* Inversion des couleurs */
                html {
                    filter: invert(1) hue-rotate(180deg);
                    background-color: #000;
                }
                
                body, main, section, article, div {
                    background-color: inherit;
                }
                
                /* Préserver les images en couleur */
                img, video, iframe {
                    filter: invert(1) hue-rotate(180deg);
                }
                
                /* Texte légible */
                body, p, span, a, h1, h2, h3, h4, h5, h6 {
                    color: inherit;
                }
                
                /* Ajustements pour une meilleure lisibilité */
                a {
                    color: #3498db;
                }
                
                code, pre {
                    background-color: #2a2a2a !important;
                    color: #e0e0e0 !important;
                }
                
                /* Réduction de la luminosité des images */
                img {
                    opacity: 0.9;
                }
                
                /* Préserver les SVGs */
                svg {
                    filter: invert(1) hue-rotate(180deg);
                }
            `;
            document.head.appendChild(darkModeStyle);
        }
    } else {
        if (style) {
            style.remove();
        }
    }
}

// Observer les changements de DOM pour les images chargées dynamiquement
const observer = new MutationObserver((mutations) => {
    mutations.forEach((mutation) => {
        if (mutation.addedNodes.length) {
            mutation.addedNodes.forEach((node) => {
                if (node.tagName === 'IMG' || node.tagName === 'VIDEO') {
                    // Appliquer le style de dark mode aux nouveaux éléments
                    node.style.filter = 'invert(1) hue-rotate(180deg)';
                }
            });
        }
    });
});

// Démarrer l'observation
observer.observe(document.body, {
    childList: true,
    subtree: true
});

console.log('Dark Mode extension content script loaded');
