#pragma once

#include <string>
#include <memory>
#include <vector>
#include <map>

/**
 * @file network_service.h
 * @brief Service réseau principal
 * 
 * Coordonne tous les aspects de la communication réseau :
 * - Requêtes HTTP/HTTPS
 * - Gestion des cookies
 * - Gestion du cache
 * - SSL/TLS
 * - WebSockets
 */

struct HTTPResponse;
struct Cookie;
class HTTPClient;
class CookieStore;
class CacheManager;
class SSLTLSManager;
class WebSocket;

typedef std::function<void(const HTTPResponse&)> HTTPCallback;
typedef std::function<void(const std::string&)> ErrorCallback;

class NetworkService {
public:
    /**
     * Constructeur du service réseau
     */
    NetworkService();
    
    /**
     * Destructeur
     */
    ~NetworkService();
    
    /**
     * Effectue une requête HTTP de manière asynchrone
     * @param url L'URL à récupérer
     * @param success_callback Callback en cas de succès
     * @param error_callback Callback en cas d'erreur
     */
    void FetchURLAsync(
        const std::string& url,
        HTTPCallback success_callback,
        ErrorCallback error_callback
    );
    
    /**
     * Effectue une requête HTTP de manière synchrone (bloquante)
     * @param url L'URL à récupérer
     * @return La réponse HTTP
     */
    HTTPResponse FetchURLSync(const std::string& url);
    
    /**
     * Effectue une requête POST avec données JSON
     * @param url L'URL cible
     * @param json_body Le corp de la requête JSON
     * @return La réponse HTTP
     */
    HTTPResponse PostJSON(const std::string& url, const std::string& json_body);
    
    /**
     * Défini un cookie
     * @param cookie Le cookie à défini
     */
    void SetCookie(const Cookie& cookie);
    
    /**
     * Récupère les cookies pour une requête
     * @param url L'URL de la requête
     * @return La valeur Cookie: header
     */
    std::string GetCookiesForRequest(const std::string& url);
    
    /**
     * Efface tous les cookies
     */
    void ClearAllCookies();
    
    /**
     * Défini la stratégie de cache
     * @param policy "Cache-First" ou "Network-First"
     */
    void SetCachePolicy(const std::string& policy);
    
    /**
     * Efface le cache
     */
    void ClearCache();
    
    /**
     * Crée une connexion WebSocket
     * @param url L'URL WebSocket
     * @return Pointeur unique vers le WebSocket
     */
    std::unique_ptr<WebSocket> CreateWebSocket(const std::string& url);
    
    /**
     * Résout un nom de domaine
     * @param hostname Le nom d'hôte à résoudre
     * @return Liste des adresses IP
     */
    std::vector<std::string> ResolveDNS(const std::string& hostname);
    
    /**
     * Obtient le gestionnaire SSL/TLS
     */
    SSLTLSManager& GetSSLManager();
    
    /**
     * Ajoute un intercepteur de requête
     * Utile pour les extensions et les outils de débogage
     */
    typedef std::function<std::string(const std::string&)> RequestInterceptor;
    void AddRequestInterceptor(RequestInterceptor interceptor);
    
    /**
     * Affiche les statistiques réseau
     */
    void PrintStatistics() const;
    
    /**
     * Obtient les statistiques réseau
     */
    struct Stats {
        int total_requests = 0;
        int successful_requests = 0;
        int failed_requests = 0;
        double total_bandwidth_mb = 0.0;
        double average_latency_ms = 0.0;
    };
    Stats GetStatistics() const;

private:
    std::unique_ptr<HTTPClient> http_client_;
    std::unique_ptr<CookieStore> cookie_store_;
    std::unique_ptr<CacheManager> cache_manager_;
    std::unique_ptr<SSLTLSManager> ssl_manager_;
    
    std::vector<RequestInterceptor> interceptors_;
    
    mutable Stats stats_;
    
    /**
     * Applique les intercepteurs à une requête
     */
    std::string ApplyInterceptors(const std::string& url);
};

/**
 * Exemple d'utilisation :
 * 
 * NetworkService network;
 * 
 * // Requête synchrone
 * auto response = network.FetchURLSync("https://example.com");
 * 
 * // Requête asynchrone
 * network.FetchURLAsync(
 *     "https://api.example.com/data",
 *     [](const HTTPResponse& res) {
 *         std::cout << "Status: " << res.status_code << std::endl;
 *     },
 *     [](const std::string& error) {
 *         std::cerr << "Error: " << error << std::endl;
 *     }
 * );
 * 
 * // WebSocket
 * auto ws = network.CreateWebSocket("wss://echo.websocket.org");
 * ws->Send("Hello!");
 */
