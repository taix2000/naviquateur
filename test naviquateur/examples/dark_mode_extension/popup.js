// popup.js - Logique du popup de l'extension

document.addEventListener('DOMContentLoaded', () => {
    const toggleBtn = document.getElementById('toggle-btn');
    const statusDiv = document.getElementById('status');
    const settingsLink = document.getElementById('settings-link');
    
    // Charger l'état du dark mode
    chrome.runtime.sendMessage({action: 'getDarkModeStatus'}, (response) => {
        updateUI(response.enabled);
    });
    
    // Bouton de basculement
    toggleBtn.addEventListener('click', () => {
        chrome.runtime.sendMessage({action: 'toggleDarkMode'}, (response) => {
            updateUI(response.enabled);
        });
    });
    
    // Lien vers les paramètres
    settingsLink.addEventListener('click', (e) => {
        e.preventDefault();
        chrome.runtime.openOptionsPage();
    });
    
    // Mettre à jour l'interface
    function updateUI(enabled) {
        toggleBtn.textContent = enabled ? '✓ Dark Mode activé' : '✗ Dark Mode désactivé';
        toggleBtn.classList.toggle('on', enabled);
        statusDiv.textContent = enabled ? '🌙 Mode sombre activé' : '☀️ Mode clair';
    }
});

// Fermer le popup après un délai
setTimeout(() => {
    window.close();
}, 3000);
