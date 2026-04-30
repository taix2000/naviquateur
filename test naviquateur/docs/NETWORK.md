# Gestionnaire Réseau - Documentation Technique

## 🌐 Vue d'Ensemble

Le gestionnaire réseau gère tous les aspects de la communication réseau : HTTP, HTTPS, WebSockets, caching, cookies, et sécurité SSL/TLS.

## 🏗️ Architecture du Network Service

```
┌─────────────────────────────────────────┐
│          Network Service Main            │
│  (Coordination et gestion de requests)   │
└──────────────┬──────────────────────────┘
               │
    ┌──────────┼──────────┬───────────┐
    │          │          │           │
┌───▼──┐  ┌──▼───┐  ┌──▼───┐  ┌──▼────┐
│HTTP  │  │Cookie│  │ Cache │  │SSL/TLS│
│Client│  │Store │  │Mgr    │  │ Mgr   │
└──────┘  └──────┘  └───────┘  └───────┘
```

## 1. HTTP Client

```cpp
// src/network/http_client.h
#pragma once

#include <string>
#include <map>
#include <memory>
#include <vector>
#include <functional>

struct HTTPHeaders {
    std::map<std::string, std::string> headers;
    
    void SetHeader(const std::string& name, const std::string& value);
    std::string GetHeader(const std::string& name);
    bool HasHeader(const std::string& name);
};

enum class HTTPMethod {
    GET,
    POST,
    PUT,
    DELETE,
    PATCH,
    HEAD,
    OPTIONS
};

struct HTTPRequest {
    HTTPMethod method;
    std::string url;
    HTTPHeaders headers;
    std::string body;
    
    std::map<std::string, std::string> query_params;
    unsigned int timeout_ms = 30000;
    bool follow_redirects = true;
    int max_redirects = 5;
};

struct HTTPResponse {
    int status_code;
    std::string status_message;
    HTTPHeaders headers;
    std::vector<uint8_t> body;
    
    double response_time_ms;
    std::string final_url;  // For redirects
};

typedef std::function<void(const HTTPResponse&)> HTTPCallback;
typedef std::function<void(const std::string&)> ErrorCallback;

class HTTPClient {
private:
    struct RequestContext {
        HTTPRequest request;
        HTTPCallback success_callback;
        ErrorCallback error_callback;
        
        std::chrono::system_clock::time_point start_time;
    };
    
    std::vector<std::unique_ptr<RequestContext>> pending_requests_;
    std::map<std::string, std::string> default_headers_;
    
    void AddDefaultHeaders(HTTPRequest& request);
    HTTPResponse SendRawRequest(const HTTPRequest& request);
    void HandleRedirect(const HTTPRequest& original, const HTTPResponse& response);
    
public:
    HTTPClient();
    
    // Asynchronous request
    void FetchAsync(
        const HTTPRequest& request,
        HTTPCallback success_callback,
        ErrorCallback error_callback
    );
    
    // Synchronous request (blocking)
    HTTPResponse Fetch(const HTTPRequest& request);
    
    // Convenience methods
    HTTPResponse Get(const std::string& url);
    HTTPResponse Post(const std::string& url, const std::string& body);
    HTTPResponse PostJson(const std::string& url, const std::string& json_body);
    
    void SetDefaultHeader(const std::string& name, const std::string& value);
    void SetUserAgent(const std::string& user_agent);
};
```

## 2. Cookie Store

```cpp
// src/network/cookie_store.h
#pragma once

#include <string>
#include <vector>
#include <chrono>
#include <map>

class Cookie {
public:
    std::string name;
    std::string value;
    std::string domain;
    std::string path = "/";
    
    std::chrono::system_clock::time_point expires;
    bool http_only = false;
    bool secure = false;  // HTTPS only
    std::string same_site = "Lax";  // Strict, Lax, None
    
    bool IsExpired() const;
    bool MatchesDomain(const std::string& domain) const;
    bool MatchesPath(const std::string& path) const;
    bool IsSecure() const { return secure; }
    
    std::string ToHeaderValue() const;
    static Cookie FromSetCookieHeader(const std::string& header, const std::string& request_url);
};

class CookieStore {
private:
    std::vector<Cookie> cookies_;
    const std::string cookie_db_path_ = "cookies.db";
    
    void PersistToDisk();
    void LoadFromDisk();
    void RemoveExpiredCookies();
    
public:
    CookieStore();
    ~CookieStore();
    
    void SetCookie(const Cookie& cookie);
    void SetCookieFromHeader(const std::string& set_cookie_header, const std::string& request_url);
    
    std::string GetCookiesForRequest(const std::string& url) const;
    std::vector<Cookie> GetCookies(const std::string& domain, const std::string& path) const;
    
    void DeleteCookie(const std::string& name, const std::string& domain, const std::string& path);
    void ClearAllCookies();
    void ClearExpiredCookies();
    
    size_t GetCookieCount() const { return cookies_.size(); }
};
```

## 3. Cache Manager

```cpp
// src/network/cache_manager.h
#pragma once

#include <string>
#include <map>
#include <memory>
#include <chrono>
#include <vector>

struct CacheEntry {
    std::string url;
    std::vector<uint8_t> content;
    std::map<std::string, std::string> headers;
    
    std::chrono::system_clock::time_point cache_time;
    std::chrono::system_clock::time_point expires;
    unsigned long max_age_seconds;
    
    bool IsExpired() const;
    bool IsValidated() const;
};

class CacheManager {
private:
    std::map<std::string, CacheEntry> memory_cache_;
    std::string disk_cache_dir_;
    unsigned long max_memory_cache_size_bytes_;
    unsigned long current_memory_usage_;
    
    const unsigned long DEFAULT_CACHE_SIZE = 256 * 1024 * 1024;  // 256 MB
    
    void EvictLRU();
    std::string ComputeCacheKey(const std::string& url);
    void SaveToDisk(const CacheEntry& entry);
    CacheEntry LoadFromDisk(const std::string& cache_key);
    
public:
    CacheManager(const std::string& disk_cache_dir = "~/.naviquateur/cache");
    
    // Cache operations
    void Store(const std::string& url, const CacheEntry& entry);
    CacheEntry* Get(const std::string& url);
    bool Has(const std::string& url);
    void Remove(const std::string& url);
    void Clear();
    
    // Cache control
    void SetMaxMemorySize(unsigned long bytes);
    void SetCacheExpiry(const std::string& url, unsigned long seconds);
    
    // Statistics
    void PrintStats();
};
```

## 4. SSL/TLS Manager

```cpp
// src/network/ssl_tls_manager.h
#pragma once

#include <string>
#include <vector>
#include <memory>
#include <chrono>

struct Certificate {
    std::string subject;
    std::string issuer;
    std::string fingerprint;
    std::chrono::system_clock::time_point valid_from;
    std::chrono::system_clock::time_point valid_until;
    
    bool IsValid() const;
    bool IsExpired() const;
    bool HasValidChain() const;
};

enum class CertificateErrorType {
    EXPIRED,
    INVALID_CHAIN,
    HOSTNAME_MISMATCH,
    UNTRUSTED_ROOT,
    REVOKED,
    WEAK_SIGNATURE
};

struct CertificateError {
    CertificateErrorType type;
    std::string message;
    Certificate cert;
};

class SSLTLSManager {
private:
    std::string trusted_certs_dir_;
    std::vector<Certificate> trusted_cas_;
    std::map<std::string, Certificate> certificate_cache_;
    
    bool VerifyCertificateChain(const Certificate& cert);
    bool VerifyHostname(const Certificate& cert, const std::string& hostname);
    
public:
    SSLTLSManager();
    
    // Verification
    bool VerifyServerCertificate(
        const std::string& hostname,
        const Certificate& cert
    );
    
    std::vector<CertificateError> ValidateCertificate(const Certificate& cert);
    
    // Certificate pinning (for enhanced security)
    void AddPinnedCertificate(const std::string& hostname, const Certificate& cert);
    bool IsCertificatePinned(const std::string& hostname, const Certificate& cert);
    
    // Certificate revocation check (OCSP)
    bool CheckCertificateRevocation(const Certificate& cert);
    
    // HSTS (HTTP Strict Transport Security)
    void AddHSTSPolicy(const std::string& domain, unsigned int max_age_seconds, bool include_subdomains);
    bool ShouldForceHTTPS(const std::string& domain) const;
};
```

## 5. WebSocket Support

```cpp
// src/network/websocket.h
#pragma once

#include <string>
#include <functional>
#include <memory>

enum class WebSocketState {
    CONNECTING,
    OPEN,
    CLOSING,
    CLOSED
};

enum class WebSocketOpCode {
    CONTINUATION = 0x0,
    TEXT_FRAME = 0x1,
    BINARY_FRAME = 0x2,
    CLOSE = 0x8,
    PING = 0x9,
    PONG = 0xA
};

struct WebSocketMessage {
    WebSocketOpCode opcode;
    std::string payload;
    bool is_final;
};

typedef std::function<void(const WebSocketMessage&)> WebSocketCallback;
typedef std::function<void(const std::string&)> ErrorCallback;

class WebSocket {
private:
    std::string url_;
    WebSocketState state_;
    
    WebSocketCallback message_callback_;
    ErrorCallback error_callback_;
    
    std::string GenerateMaskingKey();
    std::string MaskPayload(const std::string& payload, const std::string& mask);
    
public:
    WebSocket(const std::string& url);
    ~WebSocket();
    
    // Connection
    void Connect();
    void Close();
    
    void OnMessage(WebSocketCallback callback);
    void OnError(ErrorCallback callback);
    
    // Sending data
    void Send(const std::string& message);
    void SendBinary(const std::vector<uint8_t>& data);
    void SendPing();
    
    WebSocketState GetState() const { return state_; }
    bool IsConnected() const { return state_ == WebSocketState::OPEN; }
};
```

## 6. Network Service Main

```cpp
// src/network/network_service.h
#pragma once

#include "http_client.h"
#include "cookie_store.h"
#include "cache_manager.h"
#include "ssl_tls_manager.h"
#include "websocket.h"

class NetworkService {
private:
    std::unique_ptr<HTTPClient> http_client_;
    std::unique_ptr<CookieStore> cookie_store_;
    std::unique_ptr<CacheManager> cache_manager_;
    std::unique_ptr<SSLTLSManager> ssl_manager_;
    
    // DoH (DNS over HTTPS)
    std::string dns_server_;
    bool use_doh_ = true;
    
    // Request interceptor (for extensions, debugging, etc.)
    typedef std::function<HTTPRequest(HTTPRequest)> RequestInterceptor;
    std::vector<RequestInterceptor> request_interceptors_;
    
public:
    NetworkService();
    
    // HTTP operations
    void FetchURL(
        const std::string& url,
        HTTPCallback success,
        ErrorCallback error
    );
    
    HTTPResponse FetchURLSync(const std::string& url);
    
    // Cookie management
    void SetCookie(const Cookie& cookie);
    std::string GetCookiesForRequest(const std::string& url);
    
    // Cache management
    void SetCachePolicy(const std::string& policy);  // "Cache-First", "Network-First"
    
    // SSL/TLS
    SSLTLSManager& GetSSLManager() { return *ssl_manager_; }
    
    // WebSocket
    std::unique_ptr<WebSocket> CreateWebSocket(const std::string& url);
    
    // DNS
    void SetDNSServer(const std::string& server);
    std::vector<std::string> ResolveDNS(const std::string& hostname);
    
    // Interceptors
    void AddRequestInterceptor(RequestInterceptor interceptor);
    
    // Statistics
    void PrintNetworkStats();
};
```

## 7. Exemple d'Utilisation

```cpp
// main.cpp
#include "network_service.h"

int main() {
    NetworkService network;
    
    // Simple GET request
    HTTPResponse response = network.FetchURLSync("https://www.example.com");
    std::cout << "Status: " << response.status_code << std::endl;
    
    // Async request with callbacks
    network.FetchURL(
        "https://api.example.com/data",
        [](const HTTPResponse& response) {
            std::cout << "Response received: " << response.status_code << std::endl;
        },
        [](const std::string& error) {
            std::cerr << "Error: " << error << std::endl;
        }
    );
    
    // WebSocket connection
    auto ws = network.CreateWebSocket("wss://echo.websocket.org");
    ws->OnMessage([](const WebSocketMessage& msg) {
        std::cout << "WebSocket message: " << msg.payload << std::endl;
    });
    ws->Connect();
    ws->Send("Hello, WebSocket!");
    
    return 0;
}
```

---

**Optimisations de Performance** :
1. Connection pooling
2. HTTP pipelining
3. Compression (GZIP, Brotli)
4. DNS caching
5. Keep-alive connections
6. HTTP/2 push server

**Voir aussi** : [Architecture Générale](ARCHITECTURE.md), [Sécurité](SECURITY.md)
