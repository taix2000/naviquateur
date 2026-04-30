#pragma once

#include <string>
#include <memory>
#include <vector>
#include <map>

/**
 * @file security_manager.h
 * @brief Gestionnaire de sécurité
 * 
 * Fournit les protections de sécurité :
 * - XSS Protection
 * - CSRF Protection
 * - Content Security Policy (CSP)
 * - Sandboxing
 * - Encryption
 * - SSL/TLS Management
 */

class SiteIsolationManager;
class CSPValidator;
class XSSFilter;
class CSRFProtection;
class SandboxExecutor;
class DataEncryption;

class SecurityManager {
public:
    /**
     * Constructeur du gestionnaire de sécurité
     */
    SecurityManager();
    
    /**
     * Destructeur
     */
    ~SecurityManager();
    
    /**
     * Valide un chargement de page
     * @param url L'URL de la page
     * @param content_type Le type MIME du contenu
     * @return true si la page est sûre de charger
     */
    bool ValidatePageLoad(
        const std::string& url,
        const std::string& content_type
    );
    
    /**
     * Nettoie le contenu pour éviter les XSS
     * @param content Le contenu à nettoyer
     * @return Le contenu nettoyé
     */
    std::string SanitizeContent(const std::string& content);
    
    /**
     * Valide une demande de ressource cross-origin
     * @param requesting_origin L'origine demandant
     * @param target_origin L'origine cible
     * @return true si la requête est autorisée
     */
    bool ValidateCrossOriginRequest(
        const std::string& requesting_origin,
        const std::string& target_origin
    );
    
    /**
     * Crée un token CSRF pour un formulaire
     * @param origin L'origine du formulaire
     * @return Token CSRF
     */
    std::string CreateCSRFToken(const std::string& origin);
    
    /**
     * Valide un token CSRF
     * @param token Le token à valider
     * @param origin L'origine de la requête
     * @return true si le token est valide
     */
    bool ValidateCSRFToken(const std::string& token, const std::string& origin);
    
    /**
     * Stocke des données chiffrées
     * @param key Clé de stockage
     * @param data Les données à chiffrer
     */
    void StoreEncryptedData(const std::string& key, const std::string& data);
    
    /**
     * Récupère des données chiffrées
     * @param key Clé de stockage
     * @return Les données déchiffrées
     */
    std::string RetrieveEncryptedData(const std::string& key);
    
    /**
     * Hash un mot de passe
     * @param password Le mot de passe à hasher
     * @return Le hash du mot de passe
     */
    std::string HashPassword(const std::string& password);
    
    /**
     * Vérifie un mot de passe
     * @param password Le mot de passe
     * @param hash Le hash stocké
     * @return true si le mot de passe correspond
     */
    bool VerifyPassword(const std::string& password, const std::string& hash);
    
    /**
     * Détecte les patterns XSS dans du contenu
     * @param content Le contenu à analyser
     * @return Liste des patterns détectés
     */
    std::vector<std::string> DetectXSSPatterns(const std::string& content);
    
    /**
     * Rapporte une violation de sécurité
     * @param violation Description de la violation
     */
    void ReportViolation(const std::string& violation);
    
    /**
     * Obtient les rapports de sécurité
     */
    std::vector<std::string> GetSecurityReports() const;
    
    /**
     * Affiche un rapport de sécurité complet
     */
    void PrintSecurityReport() const;

private:
    std::unique_ptr<SiteIsolationManager> site_isolation_;
    std::unique_ptr<CSPValidator> csp_validator_;
    std::unique_ptr<XSSFilter> xss_filter_;
    std::unique_ptr<CSRFProtection> csrf_protection_;
    std::unique_ptr<SandboxExecutor> sandbox_;
    std::unique_ptr<DataEncryption> encryption_;
    
    std::vector<std::string> violation_reports_;
    
    void LogViolation(const std::string& violation);
};

/**
 * Exemple d'utilisation :
 * 
 * SecurityManager security;
 * 
 * // Valider le chargement de page
 * if (security.ValidatePageLoad(url, "text/html")) {
 *     // Nettoyer le contenu
 *     auto safe_html = security.SanitizeContent(html);
 * }
 * 
 * // Gestion des mots de passe
 * auto hash = security.HashPassword("monMotDePasse");
 * if (security.VerifyPassword("monMotDePasse", hash)) {
 *     // Authentification réussie
 * }
 * 
 * // Détection XSS
 * auto patterns = security.DetectXSSPatterns(user_input);
 * if (!patterns.empty()) {
 *     std::cerr << "XSS detected!" << std::endl;
 * }
 */
