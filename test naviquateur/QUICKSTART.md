# Guide d'Démarrage Rapide - Naviquateur

## 📋 Prérequis

### Windows
- Visual Studio 2019+ ou Clang++
- CMake 3.15+
- Git
- Node.js 16+ (optionnel, pour les extensions)

### Linux (Ubuntu/Debian)
```bash
sudo apt-get install build-essential cmake git libssl-dev libsqlite3-dev
```

### macOS
```bash
brew install cmake openssl sqlite3
```

## 🚀 Installation Rapide

### 1. Cloner le projet
```bash
git clone https://github.com/yourusername/naviquateur.git
cd naviquateur
```

### 2. Créer le répertoire de build
```bash
mkdir build
cd build
```

### 3. Configurer le projet
```bash
# Configuration de base
cmake ..

# Configuration avec tests
cmake -DBUILD_TESTS=ON ..

# Configuration avec documentation
cmake -DBUILD_DOCS=ON ..

# Configuration release (optimisée)
cmake -DCMAKE_BUILD_TYPE=Release ..

# Configuration debug (avec symboles)
cmake -DCMAKE_BUILD_TYPE=Debug ..
```

### 4. Compiler
```bash
# Sur Linux/macOS
make -j$(nproc)

# Sur Windows avec Visual Studio
cmake --build . --config Release

# Ou avec Ninja
ninja
```

### 5. Lancer le navigateur
```bash
# Sur tous les systèmes
./bin/naviquateur

# Ou directement depuis build
cmake --build . --target run
```

## 🏗️ Structure du Projet

```
naviquateur/
├── src/
│   ├── main.cpp                    # Point d'entrée
│   ├── rendering_engine/           # Moteur de rendu
│   ├── ui/                         # Interface utilisateur
│   ├── network/                    # Service réseau
│   ├── security/                   # Gestionnaire de sécurité
│   ├── multiprocess/               # Architecture multi-processus
│   └── extensions/                 # Système d'extensions
├── docs/                           # Documentation
│   ├── ARCHITECTURE.md            # Architecture générale
│   ├── RENDERING_ENGINE.md        # Moteur de rendu
│   ├── NETWORK.md                 # Gestion réseau
│   ├── SECURITY.md                # Sécurité
│   ├── MULTIPROCESS.md            # Multi-processus
│   └── EXTENSIONS.md              # Extensions
├── tests/                          # Tests
├── CMakeLists.txt                  # Configuration CMake
├── README.md                       # Documentation principale
└── LICENSE                         # Licence

```

## 🧪 Exécuter les Tests

```bash
# Compiler avec tests activés
cmake -DBUILD_TESTS=ON ..
make -j$(nproc)

# Exécuter tous les tests
ctest --output-on-failure

# Exécuter un test spécifique
ctest -R RenderingEngineTests --output-on-failure

# Tests avec verbose
ctest --verbose
```

## 📦 Dépendances Principales

| Dépendance | Utilisation | Optionnel |
|-----------|-------------|----------|
| C++17 | Langage | Non |
| OpenSSL | SSL/TLS | Non |
| SQLite3 | Base de données | Oui |
| V8 | JavaScript | Oui |
| nlohmann/json | JSON | Non |
| GTest | Tests | Oui |
| Doxygen | Documentation | Oui |

## 🔧 Optiosn de Compilation

```bash
# Activer les tests
cmake -DBUILD_TESTS=ON ..

# Activer la documentation Doxygen
cmake -DBUILD_DOCS=ON ..

# Activer les sanitizers (détection de bugs)
cmake -DENABLE_SANITIZERS=ON ..

# Activer clang-tidy
cmake -DENABLE_CLANG_TIDY=ON ..
```

## 🐛 Débogage

### Avec GDB (Linux/macOS)
```bash
# Compiler avec symboles de debug
cmake -DCMAKE_BUILD_TYPE=Debug ..
make -j$(nproc)

# Lancer avec GDB
gdb ./bin/naviquateur

# Commandes GDB basiques
(gdb) break main
(gdb) run
(gdb) next
(gdb) step
(gdb) print variable_name
(gdb) continue
```

### Avec LLDB (macOS)
```bash
lldb ./bin/naviquateur
(lldb) breakpoint set --name main
(lldb) run
(lldb) next
(lldb) step
(lldb) frame variable
```

### Avec Visual Studio (Windows)
- Ouvrir CMake dans Visual Studio
- ou exécuter : `cmake --open .`
- ou générer une solution Visual Studio

## 📚 Documentation Complète

Consultez les fichiers de documentation détaillés :

- **[ARCHITECTURE.md](docs/ARCHITECTURE.md)** - Architecture multi-processus
- **[RENDERING_ENGINE.md](docs/RENDERING_ENGINE.md)** - Détails du moteur de rendu
- **[NETWORK.md](docs/NETWORK.md)** - Gestion réseau et protocoles
- **[SECURITY.md](docs/SECURITY.md)** - Implémentation de la sécurité
- **[MULTIPROCESS.md](docs/MULTIPROCESS.md)** - Architecture des processus
- **[EXTENSIONS.md](docs/EXTENSIONS.md)** - Système d'extensions

## 🔨 Commandes Utiles

```bash
# Générer la documentation
cmake --build . --target docs

# Nettoyer le build
cmake --build . --target clean

# Reconfigurer après changement CMakeLists
cmake ..

# Construire tout en verbose
make VERBOSE=1

# Afficher les cibles disponibles
cmake --build . --target help | grep -v "^make"
```

## 🐳 Docker (optionnel)

```dockerfile
FROM ubuntu:22.04

# Installation des dépendances
RUN apt-get update && apt-get install -y \
    build-essential cmake git \
    libssl-dev libsqlite3-dev

WORKDIR /naviquateur
COPY . .

# Build
RUN mkdir build && cd build && \
    cmake .. && \
    make -j$(nproc)

# Lancer
CMD ["./bin/naviquateur"]
```

## ⚠️ Troubleshooting

### Erreur: CMake not found
```bash
# Windows: Télécharger de https://cmake.org/download/
# Linux: sudo apt-get install cmake
# macOS: brew install cmake
```

### Erreur: OpenSSL not found
```bash
# Windows: Installer OpenSSL depuis https://slproweb.com/products/Win32OpenSSL.html
# Linux: sudo apt-get install libssl-dev
# macOS: brew install openssl
```

### Erreur: Compilation C++17
```bash
# Vérifier que le compilateur supporte C++17
g++ --version   # GCC 5.0+
clang --version # Clang 3.5+
```

### Build très lent
```bash
# Utiliser Ninja au lieu de Make
# Windows/Linux/macOS
cmake -GNinja ..
ninja -j$(nproc)

# Ou paralléliser Make
make -j8  # ou le nombre de cœurs de votre CPU
```

## 🌟 Prochaines Étapes

1. **Lire la documentation** : Commencez par [ARCHITECTURE.md](docs/ARCHITECTURE.md)
2. **Explorer le code** : Regardez les fichiers d'en-tête dans `src/`
3. **Écrire une extension** : Consultez [EXTENSIONS.md](docs/EXTENSIONS.md)
4. **Participer** : Voir [CONTRIBUTING.md](CONTRIBUTING.md)

## 📞 Support

- Issues GitHub : https://github.com/yourusername/naviquateur/issues
- Discussions : https://github.com/yourusername/naviquateur/discussions
- Documentation : https://naviquateur.dev/docs

---

**Dernière mise à jour** : 30 avril 2026
