// background.js - Service Worker pour l'extension Dark Mode

// Stocker l'état du dark mode
let darkModeEnabled = false;

// Charger l'état au démarrage
chrome.storage.local.get('darkModeEnabled', (result) => {
    darkModeEnabled = result.darkModeEnabled || false;
    chrome.action.setBadgeText({text: darkModeEnabled ? 'ON' : 'OFF'});
    chrome.action.setBadgeBackgroundColor({color: darkModeEnabled ? '#4CAF50' : '#666666'});
});

// Écouter les clics sur le bouton de l'action
chrome.action.onClicked.addListener((tab) => {
    toggleDarkMode(tab);
});

// Écouter la commande clavier
chrome.commands.onCommand.addListener((command) => {
    if (command === 'toggle-dark-mode') {
        chrome.tabs.query({active: true, currentWindow: true}, (tabs) => {
            toggleDarkMode(tabs[0]);
        });
    }
});

// Écouter les messages depuis le content script
chrome.runtime.onMessage.addListener((request, sender, sendResponse) => {
    if (request.action === 'getDarkModeStatus') {
        sendResponse({enabled: darkModeEnabled});
    } else if (request.action === 'toggleDarkMode') {
        darkModeEnabled = !darkModeEnabled;
        chrome.storage.local.set({darkModeEnabled: darkModeEnabled});
        chrome.action.setBadgeText({text: darkModeEnabled ? 'ON' : 'OFF'});
        chrome.action.setBadgeBackgroundColor({color: darkModeEnabled ? '#4CAF50' : '#666666'});
        
        // Notifier les content scripts
        chrome.tabs.query({}, (tabs) => {
            tabs.forEach(tab => {
                chrome.tabs.sendMessage(tab.id, {
                    action: 'applyDarkMode',
                    enabled: darkModeEnabled
                }).catch(() => {
                    // Certains onglets ne peuvent pas recevoir de messages
                });
            });
        });
        
        sendResponse({enabled: darkModeEnabled});
    }
});

// Appliquer le dark mode automatiquement aux nouvelles pages
chrome.webNavigation.onCommitted.addListener((details) => {
    if (darkModeEnabled && details.frameId === 0) {
        chrome.tabs.sendMessage(details.tabId, {
            action: 'applyDarkMode',
            enabled: true
        }).catch(() => {
            // Page non accessible
        });
    }
});

// Fonction pour basculer le dark mode
function toggleDarkMode(tab) {
    darkModeEnabled = !darkModeEnabled;
    chrome.storage.local.set({darkModeEnabled: darkModeEnabled});
    
    chrome.action.setBadgeText({text: darkModeEnabled ? 'ON' : 'OFF'});
    chrome.action.setBadgeBackgroundColor({color: darkModeEnabled ? '#4CAF50' : '#666666'});
    
    // Envoyer un message au content script de l'onglet actif
    chrome.tabs.sendMessage(tab.id, {
        action: 'applyDarkMode',
        enabled: darkModeEnabled
    }).catch(() => {
        // Certaines pages ne sont pas accessibles (chrome://, about://, etc.)
        console.log('Could not apply dark mode to this page');
    });
}

// Logger les installations et mises à jour
chrome.runtime.onInstalled.addListener((details) => {
    if (details.reason === 'install') {
        chrome.runtime.openOptionsPage();
    } else if (details.reason === 'update') {
        console.log('Extension updated');
    }
});
