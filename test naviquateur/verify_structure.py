#!/usr/bin/env python3
"""
Script de vérification du projet Naviquateur
Vérifie que tous les fichiers et répertoires sont en place
"""

import os
import sys
from pathlib import Path

class Colors:
    GREEN = '\033[92m'
    RED = '\033[91m'
    YELLOW = '\033[93m'
    BLUE = '\033[94m'
    RESET = '\033[0m'
    BOLD = '\033[1m'

def check_file(path):
    """Vérifier si un fichier existe"""
    if os.path.isfile(path):
        return True, "✓"
    return False, "✗"

def check_dir(path):
    """Vérifier si un répertoire existe"""
    if os.path.isdir(path):
        return True, "✓"
    return False, "✗"

def print_header(title):
    """Imprimer un en-tête"""
    print(f"\n{Colors.BOLD}{Colors.BLUE}{'='*60}{Colors.RESET}")
    print(f"{Colors.BOLD}{Colors.BLUE}{title.center(60)}{Colors.RESET}")
    print(f"{Colors.BOLD}{Colors.BLUE}{'='*60}{Colors.RESET}\n")

def print_item(status, icon, name):
    """Imprimer un élément de vérification"""
    color = Colors.GREEN if status else Colors.RED
    print(f"{color}{icon}{Colors.RESET} {name}")

def main():
    """Vérifier la structure du projet"""
    
    print_header("Vérification du Projet Naviquateur")
    
    # Fichiers racine
    print(f"{Colors.BOLD}Fichiers Racine:{Colors.RESET}")
    root_files = [
        'README.md',
        'QUICKSTART.md',
        'CONTRIBUTING.md',
        'CMakeLists.txt',
        '.gitignore',
        'LICENSE'
    ]
    
    root_ok = True
    for f in root_files:
        status, icon = check_file(f)
        print_item(status, icon, f)
        root_ok = root_ok and status
    
    # Répertoires principaux
    print(f"\n{Colors.BOLD}Répertoires Principaux:{Colors.RESET}")
    dirs = [
        'src',
        'src/rendering_engine',
        'src/ui',
        'src/network',
        'src/security',
        'src/multiprocess',
        'src/extensions',
        'docs',
        'tests',
        'examples'
    ]
    
    dirs_ok = True
    for d in dirs:
        status, icon = check_dir(d)
        print_item(status, icon, d)
        dirs_ok = dirs_ok and status
    
    # Fichiers de documentation
    print(f"\n{Colors.BOLD}Documentation:{Colors.RESET}")
    docs = [
        'docs/ARCHITECTURE.md',
        'docs/RENDERING_ENGINE.md',
        'docs/NETWORK.md',
        'docs/SECURITY.md',
        'docs/MULTIPROCESS.md',
        'docs/EXTENSIONS.md',
        'docs/EXTENSION_DEVELOPMENT.md'
    ]
    
    docs_ok = True
    for d in docs:
        status, icon = check_file(d)
        print_item(status, icon, d)
        docs_ok = docs_ok and status
    
    # Fichiers source
    print(f"\n{Colors.BOLD}Fichiers Source:{Colors.RESET}")
    src_files = [
        'src/main.cpp',
        'src/rendering_engine/rendering_engine.h',
        'src/network/network_service.h',
        'src/security/security_manager.h',
        'src/multiprocess/process_manager.h',
        'src/extensions/extension_manager.h'
    ]
    
    src_ok = True
    for f in src_files:
        status, icon = check_file(f)
        print_item(status, icon, f)
        src_ok = src_ok and status
    
    # Exemples d'extensions
    print(f"\n{Colors.BOLD}Exemples d'Extensions:{Colors.RESET}")
    examples = [
        'examples/dark_mode_extension/manifest.json',
        'examples/dark_mode_extension/background.js',
        'examples/dark_mode_extension/content.js',
        'examples/dark_mode_extension/popup.html',
        'examples/dark_mode_extension/popup.js',
        'examples/dark_mode_extension/dark-mode.css'
    ]
    
    examples_ok = True
    for e in examples:
        status, icon = check_file(e)
        print_item(status, icon, e)
        examples_ok = examples_ok and status
    
    # Tests
    print(f"\n{Colors.BOLD}Tests:{Colors.RESET}")
    tests = [
        'tests/test_components.cpp'
    ]
    
    tests_ok = True
    for t in tests:
        status, icon = check_file(t)
        print_item(status, icon, t)
        tests_ok = tests_ok and status
    
    # Résumé
    print_header("Résumé")
    
    all_ok = root_ok and dirs_ok and docs_ok and src_ok and examples_ok and tests_ok
    
    print(f"Fichiers racine:      {Colors.GREEN if root_ok else Colors.RED}{'✓' if root_ok else '✗'}{Colors.RESET}")
    print(f"Répertoires:          {Colors.GREEN if dirs_ok else Colors.RED}{'✓' if dirs_ok else '✗'}{Colors.RESET}")
    print(f"Documentation:        {Colors.GREEN if docs_ok else Colors.RED}{'✓' if docs_ok else '✗'}{Colors.RESET}")
    print(f"Fichiers source:      {Colors.GREEN if src_ok else Colors.RED}{'✓' if src_ok else '✗'}{Colors.RESET}")
    print(f"Exemples:             {Colors.GREEN if examples_ok else Colors.RED}{'✓' if examples_ok else '✗'}{Colors.RESET}")
    print(f"Tests:                {Colors.GREEN if tests_ok else Colors.RED}{'✓' if tests_ok else '✗'}{Colors.RESET}")
    
    print()
    
    if all_ok:
        print(f"{Colors.GREEN}{Colors.BOLD}✓ Tous les fichiers sont en place !{Colors.RESET}")
        print(f"\n{Colors.BOLD}Prochaines étapes:{Colors.RESET}")
        print(f"1. cd build && cmake ..")
        print(f"2. make -j$(nproc)")
        print(f"3. ./bin/naviquateur")
        print()
        return 0
    else:
        print(f"{Colors.RED}{Colors.BOLD}✗ Certains fichiers manquent{Colors.RESET}")
        print()
        return 1

if __name__ == '__main__':
    sys.exit(main())
