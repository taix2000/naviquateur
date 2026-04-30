# Système d'Extensions - Documentation Technique

## 🔌 Vue d'Ensemble

Naviquateur dispose d'un système d'extensions puissant permettant aux développeurs d'ajouter des fonctionnalités sans modifier le code source.

## 📊 Architecture des Extensions

```
┌──────────────────────────────────┐
│   Extension Manifest (JSON)      │
│   - Metadata                     │
│   - Permissions                  │
│   - Icons, descriptions          │
└──────────────────────────────────┘
           │
┌──────────▼──────────────────────┐
│   Extension Manager              │
│   - Install/Uninstall           │
│   - Load/Unload                 │
│   - Permission check            │
└──────────────────────────────────┘
           │
    ┌──────┴──────┬──────────┐
    │             │          │
┌───▼──┐    ┌────▼───┐  ┌──▼────┐
│Content│    │Background │UI
│Script │    │Script     │Script
└───────┘    └───────────┘└───────┘
```

## 1. Extension Manifest

```json
{
  "manifest_version": 3,
  "name": "Exemple d'extension Naviquateur",
  "version": "1.0.0",
  "description": "Une extension exemple pour Naviquateur",
  "author": "Extension Developer",
  
  "icons": {
    "16": "images/icon16.png",
    "48": "images/icon48.png",
    "128": "images/icon128.png"
  },
  
  "permissions": [
    "activeTab",
    "scripting",
    "storage",
    "webRequest",
    "cookies",
    "history",
    "tabs",
    "webNavigation"
  ],
  
  "host_permissions": [
    "https://*.example.com/*",
    "https://*.api.example.com/*"
  ],
  
  "background": {
    "service_worker": "background.js"
  },
  
  "content_scripts": [
    {
      "matches": ["https://*.example.com/*"],
      "js": ["content.js"],
      "css": ["content.css"],
      "run_at": "document_start"
    }
  ],
  
  "action": {
    "default_title": "Mon Extension",
    "default_icon": "images/icon48.png",
    "default_popup": "popup.html"
  },
  
  "options_page": "options.html",
  
  "web_accessible_resources": [
    {
      "resources": ["images/*", "fonts/*"],
      "matches": ["https://*.example.com/*"]
    }
  ],
  
  "commands": {
    "toggle-feature": {
      "suggested_key": {
        "default": "Ctrl+Shift+Y"
      },
      "description": "Activer/désactiver la fonctionnalité"
    }
  }
}
```

## 2. Extension Manager

```cpp
// src/extensions/extension_manager.h
#pragma once

#include <string>
#include <vector>
#include <map>
#include <memory>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

enum class ExtensionState {
    UNINSTALLED,
    INSTALLING,
    INSTALLED,
    LOADING,
    LOADED,
    UNLOADING,
    DISABLED,
    ERROR
};

struct ExtensionManifest {
    int manifest_version = 3;
    std::string name;
    std::string version;
    std::string description;
    std::string author;
    
    std::map<std::string, std::string> icons;
    std::vector<std::string> permissions;
    std::vector<std::string> host_permissions;
    
    std::string background_script;
    struct ContentScript {
        std::vector<std::string> matches;
        std::string js;
        std::string css;
        std::string run_at = "document_end";
    };
    std::vector<ContentScript> content_scripts;
    
    struct Action {
        std::string title;
        std::string icon;
        std::string popup;
    } action;
    
    std::string options_page;
    
    static ExtensionManifest FromJSON(const json& data);
    json ToJSON() const;
};

class Extension {
private:
    std::string id_;
    std::string path_;
    ExtensionManifest manifest_;
    ExtensionState state_;
    
    json persistent_storage_;
    
public:
    Extension(const std::string& id, const std::string& path);
    
    // Manifest
    bool LoadManifest();
    const ExtensionManifest& GetManifest() const { return manifest_; }
    
    // State
    ExtensionState GetState() const { return state_; }
    void SetState(ExtensionState state) { state_ = state; }
    
    // Storage
    void StoreData(const std::string& key, const json& value);
    json RetrieveData(const std::string& key);
    
    // Paths
    std::string GetPath() const { return path_; }
    std::string GetBackgroundScriptPath() const;
    std::string GetContentScriptPath(int index) const;
    
    // ID
    std::string GetID() const { return id_; }
    std::string GetVersion() const { return manifest_.version; }
    std::string GetName() const { return manifest_.name; }
};

class ExtensionManager {
private:
    std::map<std::string, std::unique_ptr<Extension>> extensions_;
    std::string extensions_dir_;
    
    struct PermissionRequest {
        std::string extension_id;
        std::vector<std::string> requested_permissions;
        std::function<void(bool)> callback;
    };
    
    std::vector<PermissionRequest> pending_permission_requests_;
    
    std::string GenerateExtensionId();
    bool ValidateManifest(const ExtensionManifest& manifest);
    
public:
    ExtensionManager(const std::string& extensions_dir = "~/.naviquateur/extensions");
    
    // Extension installation
    bool InstallExtension(const std::string& extension_path);
    bool UninstallExtension(const std::string& extension_id);
    
    // Extension loading
    bool LoadExtension(const std::string& extension_id);
    bool UnloadExtension(const std::string& extension_id);
    void LoadAllExtensions();
    
    // Extension management
    Extension* GetExtension(const std::string& extension_id);
    std::vector<Extension*> GetLoadedExtensions();
    std::vector<Extension*> GetAllExtensions();
    
    // Permissions
    bool HasPermission(const std::string& extension_id, const std::string& permission);
    void RequestPermission(const std::string& extension_id, const std::vector<std::string>& permissions);
    void GrantPermission(const std::string& extension_id, const std::string& permission);
    void DenyPermission(const std::string& extension_id, const std::string& permission);
    
    // Update
    bool UpdateExtension(const std::string& extension_id, const std::string& new_path);
};
```

## 3. Extension API

```cpp
// src/extensions/extension_api.h
#pragma once

#include <string>
#include <vector>
#include <map>
#include <functional>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class ExtensionAPI {
public:
    // Runtime API
    class Runtime {
    public:
        static void SendMessage(
            const std::string& extension_id,
            const json& message,
            std::function<void(const json&)> callback
        );
        
        static void OnMessage(
            const std::string& extension_id,
            std::function<void(const json&, std::function<void(const json&)>)> callback
        );
        
        static std::string GetURL(const std::string& extension_id, const std::string& path);
        static json GetManifest(const std::string& extension_id);
    };
    
    // Tabs API
    class Tabs {
    public:
        struct Tab {
            int id;
            std::string url;
            std::string title;
            bool is_active;
            int window_id;
        };
        
        static void Query(
            const json& query_info,
            std::function<void(const std::vector<Tab>&)> callback
        );
        
        static void ExecuteScript(
            int tab_id,
            const std::string& script,
            std::function<void(const json&)> callback
        );
        
        static void SendMessage(
            int tab_id,
            const json& message,
            std::function<void(const json&)> callback
        );
        
        static void OnUpdated(
            std::function<void(int, const Tab&)> callback
        );
    };
    
    // Storage API
    class Storage {
    public:
        class Sync {
        public:
            static void Set(const std::map<std::string, json>& items);
            static void Get(const std::vector<std::string>& keys, 
                          std::function<void(const json&)> callback);
            static void OnChanged(std::function<void(const json&)> callback);
        };
        
        class Local {
        public:
            static void Set(const std::map<std::string, json>& items);
            static void Get(const std::vector<std::string>& keys,
                          std::function<void(const json&)> callback);
            static void Clear();
        };
    };
    
    // WebRequest API
    class WebRequest {
    public:
        static void OnBeforeRequest(
            std::function<bool(const std::string& url)> callback
        );
        
        static void OnBeforeSendHeaders(
            std::function<void(std::map<std::string, std::string>&)> callback
        );
    };
    
    // Content Scripts Messaging
    class ContentScript {
    public:
        static void OnMessage(
            std::function<void(const json&, std::function<void(const json&)>)> callback
        );
        
        static void SendToBackground(const json& message);
    };
};
```

## 4. Content Script Example

```javascript
// content.js
// Ce script s'exécute dans le contexte de la page

// Écouter les messages du background script
chrome.runtime.onMessage.addListener(function(request, sender, sendResponse) {
    if (request.action === "highlight") {
        // Mettre en évidence le texte si nécessaire
        const elements = document.querySelectorAll(request.selector);
        elements.forEach(el => {
            el.style.backgroundColor = "yellow";
        });
        sendResponse({status: "highlighted"});
    }
});

// Modifier le DOM
document.addEventListener('DOMContentLoaded', function() {
    // Ajouter un bouton personnalisé
    const button = document.createElement('button');
    button.innerHTML = 'Mon Extension';
    button.style.cssText = 'position: fixed; bottom: 10px; right: 10px; z-index: 9999;';
    button.onclick = function() {
        // Envoyer un message au background script
        chrome.runtime.sendMessage({
            action: "clicked"
        }, function(response) {
            console.log(response);
        });
    };
    document.body.appendChild(button);
});

// Injecter du CSS
const style = document.createElement('style');
style.textContent = `
    .highlighted {
        background-color: yellow !important;
        padding: 2px;
    }
`;
document.head.appendChild(style);
```

## 5. Background Script Example

```javascript
// background.js
// Ce script s'exécute en arrière-plan

// Installer l'extension
chrome.runtime.onInstalled.addListener(function(details) {
    if (details.reason === 'install') {
        // Ouvrir la page d'options
        chrome.runtime.openOptionsPage();
    }
});

// Écouter les messages
chrome.runtime.onMessage.addListener(function(request, sender, sendResponse) {
    if (request.action === 'clicked') {
        // Récupérer l'onglet actif
        chrome.tabs.query({active: true}, function(tabs) {
            const tab = tabs[0];
            
            // Envoyer un message au content script
            chrome.tabs.sendMessage(tab.id, {
                action: 'highlight',
                selector: 'h1'
            }, function(response) {
                console.log(response);
            });
        });
        
        sendResponse({status: "processed"});
    }
});

// Écouter les changements de navigation
chrome.webNavigation.onCommitted.addListener(function(details) {
    if (details.frameId === 0) {
        console.log('Page chargée:', details.url);
    }
});

// Gestion du stockage
function saveSettings(settings) {
    chrome.storage.sync.set(settings);
}

function loadSettings(callback) {
    chrome.storage.sync.get(null, callback);
}
```

## 6. Permission System

```cpp
// src/extensions/permission_system.h
#pragma once

#include <string>
#include <vector>
#include <set>
#include <map>

enum class PermissionLevel {
    OPTIONAL,
    REQUIRED,
    DANGEROUS
};

struct Permission {
    std::string name;
    std::string description;
    PermissionLevel level;
    
    std::string required_capability;  // what the extension can do
};

class PermissionSystem {
private:
    static const std::map<std::string, Permission> ALL_PERMISSIONS;
    
    std::map<std::string, std::set<std::string>> granted_permissions_;  // ext_id -> permissions
    
public:
    // Permission queries
    bool IsPermissionGranted(const std::string& extension_id, const std::string& permission);
    std::vector<std::string> GetGrantedPermissions(const std::string& extension_id);
    
    // Permission management
    void GrantPermission(const std::string& extension_id, const std::string& permission);
    void RevokePermission(const std::string& extension_id, const std::string& permission);
    
    // Validation
    bool IsValidPermission(const std::string& permission);
    PermissionLevel GetPermissionLevel(const std::string& permission);
    
    // Dangerous operations check
    bool RequiresUserConfirm(const std::string& permission) const;
};
```

## 7. Extension Execution Environment

```cpp
// src/extensions/extension_context.h
#pragma once

#include "extension_api.h"
#include <memory>
#include <v8.h>

class ExtensionContext {
private:
    std::string extension_id_;
    v8::Isolate* isolate_;
    std::unique_ptr<v8::Global<v8::Context>> context_;
    
    // Initialize extension globals
    void InitializeGlobals();
    void RegisterAPIs();
    
public:
    ExtensionContext(const std::string& extension_id);
    ~ExtensionContext();
    
    // Execute script
    v8::Local<v8::Value> ExecuteScript(const std::string& script);
    
    // Call function
    v8::Local<v8::Value> CallFunction(
        const std::string& function_name,
        const std::vector<v8::Local<v8::Value>>& args
    );
    
    std::string GetExtensionId() const { return extension_id_; }
};
```

## 8. Exemple d'Extension Complète

### manifest.json
```json
{
  "manifest_version": 3,
  "name": "TODO Extension",
  "version": "1.0.0",
  "description": "Gestion des tâches intégrée au navigateur",
  "permissions": ["storage", "scripting", "webNavigation"],
  "background": {
    "service_worker": "background.js"
  },
  "action": {
    "default_title": "TODO",
    "default_popup": "popup.html",
    "default_icon": "icon.png"
  }
}
```

### popup.js
```javascript
document.addEventListener('DOMContentLoaded', function() {
    const todoInput = document.getElementById('todo-input');
    const addBtn = document.getElementById('add-btn');
    const todoList = document.getElementById('todo-list');
    
    // Charger les TODOs
    chrome.storage.local.get('todos', function(result) {
        const todos = result.todos || [];
        todos.forEach(todo => {
            addTodoToUI(todo);
        });
    });
    
    // Ajouter un TODO
    addBtn.addEventListener('click', function() {
        const text = todoInput.value.trim();
        if (text) {
            const todo = {
                id: Date.now(),
                text: text,
                completed: false
            };
            
            saveTodo(todo);
            addTodoToUI(todo);
            todoInput.value = '';
        }
    });
    
    function saveTodo(todo) {
        chrome.storage.local.get('todos', function(result) {
            const todos = result.todos || [];
            todos.push(todo);
            chrome.storage.local.set({'todos': todos});
        });
    }
    
    function addTodoToUI(todo) {
        const li = document.createElement('li');
        li.innerHTML = `
            <span>${todo.text}</span>
            <button class="delete-btn" data-id="${todo.id}">Delete</button>
        `;
        
        li.querySelector('.delete-btn').addEventListener('click', function() {
            deleteTodo(todo.id);
            li.remove();
        });
        
        todoList.appendChild(li);
    }
    
    function deleteTodo(id) {
        chrome.storage.local.get('todos', function(result) {
            const todos = result.todos || [];
            const filtered = todos.filter(t => t.id !== id);
            chrome.storage.local.set({'todos': filtered});
        });
    }
});
```

---

**Bonnes Pratiques** :
1. Demander uniquement les permissions nécessaires
2. Utiliser le manifest v3
3. Implémenter un contenu script sécurisé
4. Utiliser le stockage pour persister les données
5. Tester dans plusieurs contextes
6. Respecter la vie privée de l'utilisateur
7. Gérer les erreurs correctement

**Voir aussi** : [Architecture Générale](ARCHITECTURE.md), [Sécurité](SECURITY.md)
