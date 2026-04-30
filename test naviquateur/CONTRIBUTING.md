# Naviquateur Contributing Guide

## 🤝 Comment Contribuer

Merci de votre intérêt pour Naviquateur ! Nous accueillons les contributions de tous.

### Types de Contributions

1. **Rapporter des Bugs** - Trouvez et signalez les problèmes
2. **Suggérer des Améliorations** - Proposez de nouvelles fonctionnalités
3. **Soumettre du Code** - Corrigez des bugs ou implémentez des features
4. **Améliorer la Documentation** - Clarifiez ou complétez la doc
5. **Créer des Extensions** - Développez de nouvelles extensions

## 🐛 Rapporter un Bug

### Avant de rapporter
- Vérifiez que le bug existe dans la dernière version
- Cherchez dans les issues existantes
- Rassemblez les informations pertinentes

### Créer un rapport de bug

```markdown
**Description**
Une description courte et claire du bug

**Étapes pour reproduire**
1. Allez à ...
2. Cliquez sur ...
3. Voyez le problème

**Comportement attendu**
Décrire ce qui devrait se passer

**Comportement actuel**
Décrire ce qui se passe réellement

**Environnement**
- OS: Windows 10 / Ubuntu 22.04 / macOS Big Sur
- Version: 1.0.0
- Navigateur: Naviquateur [version]

**Logs supplémentaires**
Coller le contenu des logs si pertinent
```

## ✨ Suggérer une Amélioration

```markdown
**Description**
Une description claire de l'amélioration

**Motivation**
Pourquoi cette amélioration serait utile

**Cas d'usage**
Exemple de comment on pourrait l'utiliser

**Alternatives considérées**
Toute alternative que vous avez envisagée
```

## 💻 Soumettre du Code

### Setup de développement

1. **Fork le repository**
   ```bash
   git clone https://github.com/YOUR_USERNAME/naviquateur.git
   cd naviquateur
   ```

2. **Créer une branche**
   ```bash
   git checkout -b feature/nom-de-la-feature
   # ou
   git checkout -b fix/nom-du-fix
   ```

3. **Effectuer les changements**
   - Respectez le style de code existant
   - Écrivez des commits clairs et concis
   - Testez votre code

4. **Exécuter les tests**
   ```bash
   cd build
   ctest --output-on-failure
   ```

5. **Pousser les changements**
   ```bash
   git push origin feature/nom-de-la-feature
   ```

6. **Créer une Pull Request**
   - Décrivez les changements
   - Faites référence aux issues pertinentes
   - Attendez la review

### Style de Code

#### C++
```cpp
// Nommage
class MyClassName {
    int my_member_variable_;
    void MyMethodName();
};

// Indentation (4 espaces)
if (condition) {
    DoSomething();
} else {
    DoSomethingElse();
}

// Commentaires
// Commentaire sur une ligne

/**
 * Commentaire multi-lignes sur une fonction
 * @param param Description du parametre
 * @return Description du retour
 */
```

#### JavaScript
```javascript
// Use const/let, not var
const myVariable = 'value';
let counter = 0;

// Arrow functions
const callback = (param) => {
    return param * 2;
};

// Comments
// Single line comment

/**
 * Multi-line comment
 * @param {string} param - Description
 * @returns {number} Description
 */
```

### Commits

```bash
# Format: [TYPE](scope): message

git commit -m "feat(rendering): improve text rendering performance"
git commit -m "fix(network): fix memory leak in HTTPClient"
git commit -m "docs(readme): update installation instructions"
git commit -m "test(security): add XSS filter tests"
```

Types: `feat`, `fix`, `docs`, `style`, `refactor`, `test`, `chore`

## 📋 Checklist pour les Pull Requests

- [ ] Code testé localement
- [ ] Tests existants passent (`ctest`)
- [ ] Nouveaux tests ajoutés si besoin
- [ ] Documentation mise à jour
- [ ] Commits sont atomiques et bien nommés
- [ ] Pas de fichiers non pertinents
- [ ] Les changements sont décrits clairement

## 🧪 Tests

### Ajouter des tests

```cpp
// tests/test_my_feature.cpp
#include <gtest/gtest.h>
#include "my_feature.h"

TEST(MyFeatureTest, BasicFunctionality) {
    MyClass obj;
    EXPECT_EQ(obj.GetValue(), expected);
}

TEST(MyFeatureTest, EdgeCase) {
    // Test un cas limite
}
```

### Exécuter les tests

```bash
cd build
cmake -DBUILD_TESTS=ON ..
cmake --build . -j$(nproc)
ctest --output-on-failure
```

## 📚 Documentation

### Ajouter de la documentation

- **Code comments** : Expliquez le "pourquoi", pas seulement le "quoi"
- **README** : Mise à jour si les instructions changent
- **Docs/** : Ajouter des docs pour les composants majeurs
- **API docs** : Utilisez Doxygen pour les APIs publiques

### Générer la documentation

```bash
cmake -DBUILD_DOCS=ON ..
cmake --build . --target docs
```

## 🚀 Process de Review

1. **Automatic Checks**
   - Tests unitaires
   - Linting
   - Build tests

2. **Code Review**
   - Un mainteneur revue le code
   - Questions/suggestions
   - Approbation ou changements demandés

3. **Merge**
   - Une fois approuvé
   - Merge dans `main`
   - Suppression de la branche feature

## 📈 Process de Release

1. Version bump (MAJOR.MINOR.PATCH)
2. Update CHANGELOG
3. Tag la version
4. Build et test
5. Publier la release

## 🎓 Ressources pour Développeurs

- [Architecture Overview](docs/ARCHITECTURE.md)
- [Rendering Engine](docs/RENDERING_ENGINE.md)
- [Network Layer](docs/NETWORK.md)
- [Security](docs/SECURITY.md)
- [Extension Development](docs/EXTENSION_DEVELOPMENT.md)

## 💬 Besoin d'Aide ?

- **Issues** : https://github.com/naviquateur/naviquateur/issues
- **Discussions** : https://github.com/naviquateur/naviquateur/discussions
- **Community** : https://community.naviquateur.dev
- **Email** : dev@naviquateur.dev

## 📜 Licence

En contribuant, vous acceptez que vos contributions soient sous la même licence qu'le projet (MIT).

---

**Merci de votre contribution !** 🙏
