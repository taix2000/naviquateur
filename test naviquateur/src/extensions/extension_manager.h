#pragma once

#include <string>
#include <vector>
#include <memory>
#include <map>
#include <functional>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

/**
 * @file extension_manager.h
 * @brief Gestionnaire d'extensions pour Naviquateur
 * 
 * Gère l'installation, le chargement et l'exécution des extensions
 */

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
    std::string options_page;
    
    struct Action {
        std::string title;
        std::string icon;
        std::string popup;
    } action;
    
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
    /**
     * Constructeur
     * @param id L'ID unique de l'extension
     * @param path Le chemin vers le répertoire de l'extension
     */
    Extension(const std::string& id, const std::string& path);
    
    /**
     * Charge le manifest de l'extension
     * @return true si le chargement a réussi
     */
    bool LoadManifest();
    
    /**
     * Obtient le manifest
     */
    const ExtensionManifest& GetManifest() const { return manifest_; }
    
    /**
     * Obtient l'état de l'extension
     */
    ExtensionState GetState() const { return state_; }
    
    /**
     * Défini l'état de l'extension
     */
    void SetState(ExtensionState state) { state_ = state; }
    
    /**
     * Stocke des données persistantes
     * @param key La clé de stockage
     * @param value La valeur à stocker
     */
    void StoreData(const std::string& key, const json& value);
    
    /**
     * Récupère des données persistantes
     * @param key La clé de stockage
     * @return La valeur stockée
     */
    json RetrieveData(const std::string& key);
    
    /**
     * Obtient le chemin de l'extension
     */
    std::string GetPath() const { return path_; }
    
    /**
     * Obtient le chemin du script background
     */
    std::string GetBackgroundScriptPath() const;
    
    /**
     * Obtient l'ID unique de l'extension
     */
    std::string GetID() const { return id_; }
    
    /**
     * Obtient la version de l'extension
     */
    std::string GetVersion() const { return manifest_.version; }
    
    /**
     * Obtient le nom de l'extension
     */
    std::string GetName() const { return manifest_.name; }
};

class ExtensionManager {
public:
    /**
     * Constructeur du gestionnaire d'extensions
     * @param extensions_dir Répertoire contenant les extensions
     */
    ExtensionManager(const std::string& extensions_dir = "~/.naviquateur/extensions");
    
    /**
     * Destructeur
     */
    ~ExtensionManager();
    
    /**
     * Installe une extension
     * @param extension_path Chemin vers le répertoire de l'extension
     * @return true si l'installation a réussi
     */
    bool InstallExtension(const std::string& extension_path);
    
    /**
     * Désinstalle une extension
     * @param extension_id L'ID de l'extension
     * @return true si la désinstallation a réussi
     */
    bool UninstallExtension(const std::string& extension_id);
    
    /**
     * Charge une extension
     * @param extension_id L'ID de l'extension
     * @return true si le chargement a réussi
     */
    bool LoadExtension(const std::string& extension_id);
    
    /**
     * Décharge une extension
     * @param extension_id L'ID de l'extension
     * @return true si le déchargement a réussi
     */
    bool UnloadExtension(const std::string& extension_id);
    
    /**
     * Charge toutes les extensions
     */
    void LoadAllExtensions();
    
    /**
     * Obtient une extension par ID
     * @param extension_id L'ID de l'extension
     * @return Pointeur vers l'extension (peut être nullptr)
     */
    Extension* GetExtension(const std::string& extension_id);
    
    /**
     * Obtient toutes les extensions chargées
     * @return Vecteur de pointeurs vers les extensions
     */
    std::vector<Extension*> GetLoadedExtensions();
    
    /**
     * Obtient toutes les extensions
     * @return Vecteur de pointeurs vers les extensions
     */
    std::vector<Extension*> GetAllExtensions();
    
    /**
     * Vérifie si une extension a une permission
     * @param extension_id L'ID de l'extension
     * @param permission Le nom de la permission
     * @return true si la permission est accordée
     */
    bool HasPermission(const std::string& extension_id, const std::string& permission) const;
    
    /**
     * Demande une permission
     * @param extension_id L'ID de l'extension
     * @param permissions Les permissions demandées
     */
    void RequestPermission(
        const std::string& extension_id,
        const std::vector<std::string>& permissions
    );
    
    /**
     * Accorde une permission
     * @param extension_id L'ID de l'extension
     * @param permission La permission à accorder
     */
    void GrantPermission(const std::string& extension_id, const std::string& permission);
    
    /**
     * Refuse une permission
     * @param extension_id L'ID de l'extension
     * @param permission La permission à refuser
     */
    void DenyPermission(const std::string& extension_id, const std::string& permission);
    
    /**
     * Met à jour une extension
     * @param extension_id L'ID de l'extension
     * @param new_path Le chemin vers la nouvelle version
     * @return true si la mise à jour a réussi
     */
    bool UpdateExtension(const std::string& extension_id, const std::string& new_path);
    
    /**
     * Affiche la liste des extensions
     */
    void PrintExtensionList() const;

private:
    std::map<std::string, std::unique_ptr<Extension>> extensions_;
    std::string extensions_dir_;
    
    std::map<std::string, std::vector<std::string>> granted_permissions_;
    
    std::string GenerateExtensionId();
    bool ValidateManifest(const ExtensionManifest& manifest) const;
};

/**
 * Exemple d'utilisation :
 * 
 * ExtensionManager ext_mgr("~/.naviquateur/extensions");
 * 
 * // Installer une extension
 * if (ext_mgr.InstallExtension("/path/to/extension")) {
 *     std::cout << "Extension installed successfully" << std::endl;
 * }
 * 
 * // Charger toutes les extensions
 * ext_mgr.LoadAllExtensions();
 * 
 * // Vérifier une permission
 * if (ext_mgr.HasPermission("ext_id", "storage")) {
 *     std::cout << "Extension has storage permission" << std::endl;
 * }
 * 
 * // Afficher les extensions
 * ext_mgr.PrintExtensionList();
 */
