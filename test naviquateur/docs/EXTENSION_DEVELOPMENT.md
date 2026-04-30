# Guide du Développement d'Extensions pour Naviquateur

## 🎯 Introduction

Naviquateur dispose d'un système d'extensions puissant vous permettant d'ajouter et de personnaliser des fonctionnalités sans modifier le code source du navigateur.

## 📦 Structure d'une Extension

Chaque extension Naviquateur est un répertoire contenant au minimum :

```
my-extension/
├── manifest.json          # Fichier de configuration obligatoire
├── background.js          # Service worker (optionnel)
├── content.js             # Script d'injection (optionnel)
├── popup.html             # Interface popup (optionnel)
├── popup.js               # Logique du popup (optionnel)
├── options.html           # Page d'options (optionnel)
├── options.js             # Logique des options (optionnel)
└── images/                # Images et ressources
    ├── icon16.png
    ├── icon48.png
    └── icon128.png
```

## 📋 Manifest.json - Le Cœur de l'Extension

```json
{
  "manifest_version": 3,
  "name": "Ma Super Extension",
  "version": "1.0.0",
  "description": "Description courte de ce que fait l'extension",
  "author": "Votre Nom",
  
  "icons": {
    "16": "images/icon16.png",
    "48": "images/icon48.png",
    "128": "images/icon128.png"
  },
  
  "permissions": [
    "activeTab",
    "scripting",
    "storage"
  ],
  
  "host_permissions": [
    "https://example.com/*",
    "https://*.example.org/*"
  ],
  
  "background": {
    "service_worker": "background.js"
  },
  
  "action": {
    "default_title": "Ma Super Extension",
    "default_icon": "images/icon48.png",
    "default_popup": "popup.html"
  },
  
  "options_page": "options.html"
}
```

### Permissions Disponibles

| Permission | Accès |
|-----------|--------|
| `activeTab` | L'onglet actuellement actif |
| `scripting` | Injecter des scripts dans les pages |
| `storage` | Stockage local et synchronisé |
| `cookies` | Lire/modifier les cookies |
| `history` | Accéder à l'historique |
| `tabs` | Lister et gérer les onglets |
| `webRequest` | Intercepter les requêtes réseau |
| `webNavigation` | Suivre la navigation |
| `notifications` | Afficher des notifications |
| `geolocation` | Accéder à la géolocalisation |
| `microphone` | Accéder au microphone |
| `camera` | Accéder à la caméra |

## 🔧 Développer une Extension

### 1. Service Worker (background.js)

Le service worker s'exécute en arrière-plan. C'est l'endroit pour :
- Implémenter la logique métier
- Gérer les messages entre onglets
- Écouter les événements du navigateur

```javascript
// background.js

// Initialisation
console.log('Service worker démarré');

// Écouter l'installation de l'extension
chrome.runtime.onInstalled.addListener((details) => {
    if (details.reason === 'install') {
        // Première installation
        chrome.runtime.openOptionsPage();
    }
});

// Écouter les messages
chrome.runtime.onMessage.addListener((request, sender, sendResponse) => {
    if (request.action === 'myAction') {
        // Faire quelque chose
        sendResponse({result: 'succès'});
    }
});

// Écouter les clics sur l'icône de l'extension
chrome.action.onClicked.addListener((tab) => {
    // L'extension a été cliquée
    console.log('Extension cliquée sur:', tab.title);
});
```

### 2. Content Script (content.js)

Le content script s'exécute dans le contexte des pages web. C'est l'endroit pour :
- Modifier le DOM
- Écouter les événements de la page
- Communiquer avec le service worker

```javascript
// content.js

// Ce script est injecté dans chaque page

// Obtenir des données du DOM
const pageTitle = document.title;
const pageURL = window.location.href;

console.log(`Page: ${pageTitle} (${pageURL})`);

// Modifier le DOM
const newElement = document.createElement('div');
newElement.id = 'my-extension-widget';
newElement.textContent = 'Widget personnalisé';
newElement.style.cssText = `
    position: fixed;
    bottom: 20px;
    right: 20px;
    background: #667eea;
    color: white;
    padding: 15px 20px;
    border-radius: 8px;
    z-index: 10000;
    cursor: pointer;
`;

document.body.appendChild(newElement);

// Ajouter un événement
newElement.addEventListener('click', () => {
    // Envoyer un message au service worker
    chrome.runtime.sendMessage({
        action: 'widgetClicked',
        url: pageURL
    }, (response) => {
        console.log('Réponse du service worker:', response);
    });
});

// Écouter les messages du service worker
chrome.runtime.onMessage.addListener((request, sender, sendResponse) => {
    if (request.action === 'updateWidget') {
        newElement.textContent = request.message;
        sendResponse({status: 'updated'});
    }
});
```

### 3. Interface Popup (popup.html/popup.js)

La popup s'affiche quand l'utilisateur clique sur l'icône :

```html
<!DOCTYPE html>
<html>
<head>
    <meta charset="utf-8">
    <style>
        body {
            width: 300px;
            padding: 15px;
            font-family: Arial, sans-serif;
        }
        
        h1 {
            margin-top: 0;
            font-size: 16px;
        }
        
        button {
            width: 100%;
            padding: 8px;
            background: #667eea;
            color: white;
            border: none;
            border-radius: 4px;
            cursor: pointer;
        }
        
        button:hover {
            background: #5568d3;
        }
    </style>
</head>
<body>
    <h1>Ma Super Extension</h1>
    <p id="status">Chargement...</p>
    <button id="action-btn">Cliquez-moi</button>
    
    <script src="popup.js"></script>
</body>
</html>
```

```javascript
// popup.js

document.getElementById('action-btn').addEventListener('click', () => {
    // Obtenir l'onglet actuellement actif
    chrome.tabs.query({active: true, currentWindow: true}, (tabs) => {
        const currentTab = tabs[0];
        
        // Envoyer un message au content script
        chrome.tabs.sendMessage(currentTab.id, {
            action: 'popupClicked'
        }, (response) => {
            document.getElementById('status').textContent = response.status;
        });
    });
});

// Charger les données au démarrage
chrome.storage.local.get('myData', (result) => {
    document.getElementById('status').textContent = 
        result.myData || 'Aucune donnée stockée';
});
```

### 4. Page d'Options (options.html/options.js)

La page d'options permet à l'utilisateur de configurer l'extension :

```html
<!DOCTYPE html>
<html>
<head>
    <meta charset="utf-8">
    <title>Options de l'Extension</title>
    <style>
        body {
            font-family: Arial, sans-serif;
            max-width: 400px;
            margin: 40px auto;
            padding: 20px;
        }
        
        h1 {
            color: #333;
        }
        
        .option-group {
            margin-bottom: 20px;
        }
        
        label {
            display: block;
            margin-bottom: 5px;
            font-weight: bold;
        }
        
        input, select {
            width: 100%;
            padding: 8px;
            border: 1px solid #ddd;
            border-radius: 4px;
            font-size: 14px;
        }
        
        button {
            background: #4CAF50;
            color: white;
            padding: 10px 20px;
            border: none;
            border-radius: 4px;
            cursor: pointer;
            font-size: 16px;
        }
        
        button:hover {
            background: #45a049;
        }
        
        .status {
            margin-top: 10px;
            padding: 10px;
            border-radius: 4px;
            display: none;
        }
        
        .status.success {
            background-color: #d4edda;
            color: #155724;
        }
        
        .status.error {
            background-color: #f8d7da;
            color: #721c24;
        }
    </style>
</head>
<body>
    <h1>Options de l'Extension</h1>
    
    <div class="option-group">
        <label for="setting1">Paramètre 1:</label>
        <input type="text" id="setting1" placeholder="Entrez une valeur">
    </div>
    
    <div class="option-group">
        <label for="setting2">Paramètre 2:</label>
        <select id="setting2">
            <option value="option1">Option 1</option>
            <option value="option2">Option 2</option>
            <option value="option3">Option 3</option>
        </select>
    </div>
    
    <button id="save-btn">Enregistrer les paramètres</button>
    <div id="status" class="status"></div>
    
    <script src="options.js"></script>
</body>
</html>
```

```javascript
// options.js

// Charger les options au démarrage
chrome.storage.sync.get(['setting1', 'setting2'], (result) => {
    document.getElementById('setting1').value = result.setting1 || '';
    document.getElementById('setting2').value = result.setting2 || 'option1';
});

// Enregistrer les options
document.getElementById('save-btn').addEventListener('click', () => {
    const setting1 = document.getElementById('setting1').value;
    const setting2 = document.getElementById('setting2').value;
    
    chrome.storage.sync.set({
        setting1: setting1,
        setting2: setting2
    }, () => {
        // Afficher un message de succès
        const statusDiv = document.getElementById('status');
        statusDiv.className = 'status success';
        statusDiv.textContent = 'Paramètres enregistrés!';
        statusDiv.style.display = 'block';
        
        setTimeout(() => {
            statusDiv.style.display = 'none';
        }, 2000);
    });
});
```

## 💾 Stockage des Données

Naviquateur propose plusieurs types de stockage :

### Storage Local (Stockage local à l'appareil)
```javascript
// Enregistrer
chrome.storage.local.set({
    key1: 'valeur1',
    key2: {complexe: 'objet'}
}, () => {
    console.log('Données enregistrées');
});

// Récupérer
chrome.storage.local.get(['key1', 'key2'], (result) => {
    console.log('key1:', result.key1);
    console.log('key2:', result.key2);
});

// Écouter les changements
chrome.storage.onChanged.addListener((changes, area) => {
    console.log('Changements dans:', area);
});
```

### Storage Sync (Synchronisé entre appareils)
```javascript
chrome.storage.sync.set({myData: 'valeur'});
chrome.storage.sync.get(['myData'], (result) => {
    console.log(result.myData);
});
```

## 🔐 Permissions et Sécurité

- **Demandez uniquement les permissions nécessaires**
- Les utilisateurs verront une liste des permissions avant l'installation
- Les permissions sensibles nécessitent une confirmation en jeu

```json
{
  "manifest_version": 3,
  "name": "Extension Sécurisée",
  "permissions": [
    "storage",
    "scripting"
  ],
  "host_permissions": [
    "https://example.com/*"
  ]
}
```

## 📤 Distribuer une Extension

1. **Compresser les fichiers**
   ```bash
   zip extension.zip manifest.json background.js content.js images/ ...
   ```

2. **Installer localement pour tester**
   - Naviquateur → Menu → Extensions
   - "Charger l'extension non empaquetée"
   - Sélectionnez le répertoire

3. **Soumettre au marketplace Naviquateur**
   - https://extensions.naviquateur.dev

## 🧪 Débogrer une Extension

### Dans la Console du Navigateur
```javascript
// Afficher les stockages
chrome.storage.local.get(null, (all) => {
    console.log('Stockage local:', all);
});

// Envoyer un message de test
chrome.runtime.sendMessage({test: 'message'});
```

### Afficher les logs du Service Worker
- Naviquateur → Menu → Plus d'outils → Outils de développement
- Cherchez "Service Worker de [Nom Extension]"

## 📚 Exemple Complet: Enregistrement des Temps de Visite

```javascript
// background.js
chrome.webNavigation.onCommitted.addListener((details) => {
    if (details.frameId === 0) { // Seulement l'onglet principal
        const url = details.url;
        const timestamp = new Date().toISOString();
        
        // Enregistrer dans le stockage
        chrome.storage.local.get('visits', (result) => {
            const visits = result.visits || [];
            visits.push({url, timestamp});
            
            // Garder seulement les 100 derniers
            if (visits.length > 100) {
                visits.shift();
            }
            
            chrome.storage.local.set({visits});
        });
    }
});
```

## 🎉 Ressources Supplémentaires

- **Documentation officielle**: https://naviquateur.dev/docs/extensions
- **Exemples**: https://github.com/naviquateur/extension-examples
- **Forum**: https://community.naviquateur.dev
- **Support**: support@naviquateur.dev

---

**Bonne chance dans le développement de votre extension !** 🚀
