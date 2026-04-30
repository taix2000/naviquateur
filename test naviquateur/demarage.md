# Guide de Démarrage - Naviquateur

## 🚀 Lancer Naviquateur

Ce guide vous explique comment compiler et lancer le navigateur Naviquateur sur votre système.

---

## 📋 Prérequis

Avant de commencer, assurez-vous d'avoir installé :

### Windows
- **Visual Studio 2019+** ou **MinGW/GCC**
- **CMake 3.15+**
- **Git**
- **OpenSSL** (optionnel pour SSL/TLS)

### Linux (Ubuntu/Debian)
```bash
sudo apt-get update
sudo apt-get install build-essential cmake git libssl-dev libsqlite3-dev
```

### macOS
```bash
brew install cmake openssl sqlite3 git
```

---

## 🔧 Étapes d'Installation et de Lancement

### Étape 1 : Cloner le Projet

```bash
# Cloner le repository
git clone https://github.com/yourusername/naviquateur.git
cd naviquateur
```

### Étape 2 : Créer le Répertoire de Build

```bash
# Créer un dossier pour la compilation
mkdir build
cd build
```

### Étape 3 : Configurer le Projet avec CMake

**Sur Linux/macOS :**
```bash
cmake ..
```

**Sur Windows (avec Visual Studio) :**
```bash
cmake .. -G "Visual Studio 16 2019"
# ou pour une version plus récente
cmake .. -G "Visual Studio 17 2022"
```

**Options de configuration :**
```bash
# Configuration par défaut
cmake ..

# Avec tests unitaires
cmake -DBUILD_TESTS=ON ..

# Avec génération de documentation
cmake -DBUILD_DOCS=ON ..

# Mode Release optimisé
cmake -DCMAKE_BUILD_TYPE=Release ..

# Mode Debug avec symboles
cmake -DCMAKE_BUILD_TYPE=Debug ..

# Avec sanitizers (détection de bugs)
cmake -DENABLE_SANITIZERS=ON ..

# Tout ensemble
cmake -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTS=ON -DBUILD_DOCS=ON ..
```

### Étape 4 : Compiler le Projet

**Sur Linux/macOS :**
```bash
# Compilation simple
make

# Compilation parallélisée (plus rapide)
make -j$(nproc)

# Compilation avec affichage détaillé
make VERBOSE=1
```

**Sur Windows avec Visual Studio :**
```bash
# Mode Release
cmake --build . --config Release

# Mode Debug
cmake --build . --config Debug

# Avec parallélisation
cmake --build . --config Release -j 4
```

**Avec Ninja (alternative plus rapide) :**
```bash
cmake -GNinja ..
ninja -j$(nproc)
```

### Étape 5 : Lancer Naviquateur

**Une fois la compilation terminée :**

```bash
# Depuis le répertoire build
./bin/naviquateur

# Sur Windows
.\bin\naviquateur.exe

# Ou utilisez CMake pour exécuter
cmake --build . --target run
```

---

## ✅ Vérification de la Compilation

Pour vérifier que tout est compilé correctement :

```bash
# Depuis le répertoire build
cd build

# Vérifier que l'exécutable existe
ls -la bin/naviquateur           # Linux/macOS
dir bin\naviquateur.exe          # Windows

# Afficher l'aide
./bin/naviquateur --help
```

---

## 🧪 Exécuter les Tests (optionnel)

Si vous avez compilé avec les tests (`-DBUILD_TESTS=ON`) :

```bash
# Depuis le répertoire build
cd build

# Exécuter tous les tests
ctest --output-on-failure

# Exécuter un test spécifique
ctest -R RenderingEngineTest --output-on-failure

# Avec verbose
ctest --verbose
```

---

## 📖 Générer la Documentation (optionnel)

Si vous avez compilé avec Doxygen (`-DBUILD_DOCS=ON`) :

```bash
# Générer la documentation
make docs

# Ouvrir la documentation dans le navigateur
open docs/html/index.html        # macOS
xdg-open docs/html/index.html    # Linux
start docs\html\index.html       # Windows
```

---

## 🐛 Troubleshooting - Problèmes Courants

### ❌ Erreur : "cmake not found"

**Linux/macOS :**
```bash
# Ubuntu/Debian
sudo apt-get install cmake

# macOS
brew install cmake
```

**Windows :**
- Télécharger depuis https://cmake.org/download/
- Ajouter CMake aux variables d'environnement PATH

### ❌ Erreur : "OpenSSL not found"

**Linux/Ubuntu :**
```bash
sudo apt-get install libssl-dev
```

**macOS :**
```bash
brew install openssl
# Et ensuite
cmake -DOPENSSL_DIR=$(brew --prefix openssl) ..
```

**Windows :**
- Télécharger OpenSSL depuis https://slproweb.com/products/Win32OpenSSL.html
- Configurer le chemin dans CMake

### ❌ Erreur : "C++ compiler not found"

**Linux :**
```bash
sudo apt-get install build-essential g++
```

**macOS :**
```bash
xcode-select --install
```

**Windows :**
- Installer Visual Studio Community Edition
- Sélectionner "Desktop development with C++"

### ❌ Erreur durante la compilation : "Make not found"

**Linux :**
```bash
sudo apt-get install build-essential
```

**macOS :**
```bash
xcode-select --install
```

**Windows :**
- Utiliser Visual Studio : `cmake --build . --config Release`
- Ou installer MinGW/GCC

### ❌ Compilation très lente

Utilisez Ninja au lieu de Make :
```bash
cmake -GNinja ..
ninja -j$(nproc)
```

Ou parallélisez Make :
```bash
make -j8  # Remplacer 8 par le nombre de cœurs CPU
```

---

## 💾 Commandes Récapulatives

### Compilation Rapide Complète

**Linux/macOS :**
```bash
cd naviquateur
rm -rf build
mkdir build && cd build
cmake .. && make -j$(nproc)
./bin/naviquateur
```

**Windows (PowerShell) :**
```powershell
cd naviquateur
Remove-Item -Recurse build -ErrorAction SilentlyContinue
mkdir build | cd
cmake .. -G "Visual Studio 17 2022"
cmake --build . --config Release
.\bin\naviquateur.exe
```

### Nettoyage et Recompilation

```bash
cd naviquateur/build
make clean          # Linux/macOS
cmake --build . --target clean  # Windows
cmake ..
make -j$(nproc)
```

### Réinitialisation Complète

```bash
cd naviquateur
rm -rf build        # Linux/macOS
rmdir /s build      # Windows
mkdir build && cd build
cmake ..
make -j$(nproc)
./bin/naviquateur
```

---

## 🎯 Utilisation du Navigateur

Une fois Naviquateur lancé :

- **Entrer une URL** : Tapez l'adresse web dans la barre d'adresse
- **Navigation** : Cliquez sur des liens ou utilisez les boutons retour/avant
- **Onglets** : Ouvrez plusieurs onglets avec le bouton "+"
- **Fermer** : Fermez le navigateur comme n'importe quel programme

---

## 📚 Documentation Supplémentaire

- **[README.md](README.md)** - Vue d'ensemble générale
- **[QUICKSTART.md](QUICKSTART.md)** - Guide rapide de démarrage
- **[docs/ARCHITECTURE.md](docs/ARCHITECTURE.md)** - Architecture technique
- **[docs/EXTENSION_DEVELOPMENT.md](docs/EXTENSION_DEVELOPMENT.md)** - Créer des extensions

---

## 💬 Aide et Support

Si vous rencontrez des problèmes :

1. **Vérifiez les prérequis** - Assurez-vous que tout est installé
2. **Consultez le QUICKSTART** - Voir [QUICKSTART.md](QUICKSTART.md)
3. **Ouvrez une issue** - https://github.com/naviquateur/naviquateur/issues
4. **Consultez la FAQ** - https://naviquateur.dev/faq

---

## ✨ Prochaines Étapes

Après le lancement :

1. **Explorer le code** : Consultez [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md)
2. **Développer une extension** : Suivez [docs/EXTENSION_DEVELOPMENT.md](docs/EXTENSION_DEVELOPMENT.md)
3. **Contribuer** : Voir [CONTRIBUTING.md](CONTRIBUTING.md)

---

**Bonne navigation avec Naviquateur !** 🚀

*Dernière mise à jour : 30 avril 2026*
