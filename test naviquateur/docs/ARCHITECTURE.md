# Architecture Générale du Navigateur Naviquateur

## 📊 Vue d'Ensemble

Naviquateur suit une architecture **multi-processus** inspirée des navigateurs modernes (Chrome, Chromium). Cette approche offre :

- **Sécurité** : Isolation entre les onglets
- **Stabilité** : Un onglet défaillant n'impact pas les autres
- **Performance** : Meilleure utilisation des ressources multi-cœurs

## 🏛️ Architecture Générale

```
┌─────────────────────────────────────────────────────────┐
│                   Browser Main Process                   │
│  (Gestion des fenêtres, UI, historique, config)        │
└──────────────────┬──────────────────────────────────────┘
                   │
        ┌──────────┼──────────┬────────────┐
        │          │          │            │
   ┌────▼──┐  ┌────▼──┐  ┌──▼───┐  ┌────▼──┐
   │Renderer│  │Renderer│  │GPU   │  │Network│
   │Process1│  │Process2│  │Proc  │  │Service│
   └────────┘  └────────┘  └──────┘  └───────┘
```

## 1️⃣ Processus Principal (Browser Main Process)

### Responsabilités
- Création et gestion des fenêtres de navigateur
- Gestion des onglets et des cadres
- Interface utilisateur (UI principal)
- Gestion de l'historique et des favoris
- Profils utilisateur et synchronisation
- Gestion des extensions
- Gestion des permutations de processus

### Composants Clés

```cpp
class BrowserWindow {
    std::vector<std::unique_ptr<Tab>> tabs_;
    int active_tab_index_;
    
public:
    void CreateTab(const std::string& url);
    void CloseTab(int tab_index);
    void ActivateTab(int tab_index);
    void NavigateTo(const std::string& url);
};

class TabManager {
    std::vector<std::unique_ptr<RendererProcess>> renderer_processes_;
    std::map<int, TabInfo> tab_info_;
    
public:
    int CreateNewTab();
    void NavigateTab(int tab_id, const std::string& url);
    bool HandleTabCrash(int tab_id);
};
```

## 2️⃣ Processus de Rendu (Renderer Process)

### Responsabilités
- Exécution du HTML/CSS/JavaScript
- Construction et maintenance du DOM
- Rendu des pages web
- Gestion des événements utilisateur
- Communication avec le main process

### Isolation et Sandboxing
- Chaque onglet = un processus separate
- Les iframes générées par l'utilisateur partagent le même processus
- Les iframes de différentes origines = processus séparé (Site Isolation)

### Composants Clés

```cpp
class RendererProcess {
    std::unique_ptr<DOMTree> dom_;
    std::unique_ptr<LayoutEngine> layout_engine_;
    std::unique_ptr<JavaScriptEngine> js_engine_;
    
public:
    void LoadHTML(const std::string& html_content);
    void ExecuteScript(const std::string& javascript);
    void Render(Canvas& canvas);
};

class DOMParser {
    std::unique_ptr<DOMTree> Parse(const std::string& html);
};
```

## 3️⃣ Processus GPU (GPU Process)

### Responsabilités
- Rendu des graphiques via GPU
- Accélération matérielle
- Gestion des textures et des buffers

```cpp
class GPUProcess {
    std::unique_ptr<GraphicsContext> graphics_;
    
public:
    void RenderCompositorFrame(const CompositorFrame& frame);
    void CreateSharedSurface(int width, int height);
};
```

## 4️⃣ Processus Réseau (Network Service)

### Responsabilités
- Gestion des requêtes HTTP/HTTPS
- Gestion des WebSockets
- Gestion des cookies
- Gestion du cache
- Gestion des certificats SSL/TLS

```cpp
class NetworkServiceImpl : public NetworkService {
    std::unique_ptr<HTTPClient> http_client_;
    std::unique_ptr<CookieStore> cookie_store_;
    std::unique_ptr<CacheManager> cache_;
    
public:
    void FetchURL(const std::string& url, Callback callback);
    void SetCookie(const Cookie& cookie);
    Response GetCachedResponse(const std::string& url);
};
```

## 🔄 Flux de Communication Inter-Processus (IPC)

### Mécanismes de Communication

1. **Mojo IPC** (Chromium-like)
   - Message passing sécurisé
   - Sérialisation/désérialisation automatique
   
2. **Named Pipes** (Windows) / **Unix Sockets** (Linux)
   - Communication de bas niveau

### Exemple d'IPC

```cpp
// Main Process
void BrowserMain::NotifyRendererNavigationComplete(int tab_id) {
    auto* renderer = GetRendererProcess(tab_id);
    renderer->OnNavigationComplete(url);
}

// Renderer Process
void RendererProcess::OnNavigationComplete(const std::string& url) {
    browser_->OnLoadingComplete(url);
}
```

## 🎨 Flux de Rendu

```
1. Navigation
   └─> Network Service fetches page
       └─> Parser creates DOM
           └─> CSS Engine styles elements
               └─> Layout Engine calculates positions
                   └─> Paint creates draw commands
                       └─> Compositor creates frame
                           └─> GPU renders to screen
```

### Cycle de Rendu Détaillé

```cpp
class RenderingPipeline {
public:
    void OnNetworkResponse(const std::string& html) {
        auto dom = parser_.Parse(html);
        
        auto style_tree = css_engine_.ApplyStyles(dom);
        auto layout_tree = layout_engine_.CalculateLayout(style_tree);
        
        auto draw_commands = painter_.Paint(layout_tree);
        auto frame = compositor_.CreateFrame(draw_commands);
        
        gpu_->RenderFrame(frame);
    }
};
```

## 🔐 Architecture de Sécurité

### Niveaux de Sécurité

```
┌─────────────────────────────────────┐
│  Server-Side Security               │
│  (HTTPS, HSTS, CSP)                 │
└─────────────┬───────────────────────┘
              │
┌─────────────▼───────────────────────┐
│  Process Isolation & Sandboxing      │
│  (Site Isolation, Same-Origin)      │
└─────────────┬───────────────────────┘
              │
┌─────────────▼───────────────────────┐
│  User Data Protection                │
│  (Encrypted storage, Privacy)        │
└─────────────────────────────────────┘
```

## 🌐 Gestion des Extensions

```cpp
class ExtensionManager {
    std::map<std::string, Extension> extensions_;
    
public:
    bool InstallExtension(const std::string& path);
    void ExecuteContentScript(int tab_id, const Extension& ext);
    PermissionLevel CheckPermission(const Extension& ext, const std::string& perm);
};
```

## 📊 États des Processus

```
RendererProcess States:
  INITIAL → LOADING → RENDERING → IDLE
    ↓
   ERROR → CRASHED → RELAUNCH
```

## 🔧 Configuration et Initialisation

```cpp
class BrowserConfiguration {
    struct Config {
        int max_renderer_processes = 10;
        int cache_size_mb = 256;
        bool enable_gpu = true;
        bool enable_extensions = true;
        std::string user_data_dir;
    };
    
    Config Load();
    void Validate();
};
```

## 📈 Performance et Optimisation

1. **Lazy Loading** : Les ressources sont chargées à la demande
2. **Caching** : Gestion intelligente du cache
3. **Worker Threads** : Exécution asynchrone des tâches lourdes
4. **Compositing** : Mise en cache des couches statiques

---

**Voir aussi** :
- [Moteur de Rendu](RENDERING_ENGINE.md)
- [Gestion Réseau](NETWORK.md)
- [Sécurité](SECURITY.md)
