# Sécurité - Documentation Technique

## 🔐 Vue d'Ensemble

Naviquateur implémente plusieurs couches de sécurité pour protéger les utilisateurs contre les menaces web courantes.

## 🏛️ Pile de Sécurité

```
┌──────────────────────────┐
│  HTTPS/TLS               │ Transport Security
└──────────────────────────┘
         │
┌──────────────────────────┐
│ Certificate Validation   │ Trust & Authentication
└──────────────────────────┘
         │
┌──────────────────────────┐
│ Same-Origin Policy       │ Web Security
└──────────────────────────┘
         │
┌──────────────────────────┐
│ CSP (Content Security)   │ Attack Prevention
└──────────────────────────┘
         │
┌──────────────────────────┐
│ Process Sandboxing       │ Isolation
└──────────────────────────┘
         │
┌──────────────────────────┐
│ User Data Protection     │ Privacy & Encryption
└──────────────────────────┘
```

## 1. Same-Origin Policy et Site Isolation

```cpp
// src/security/origin.h
#pragma once

#include <string>

class Origin {
public:
    std::string scheme;      // http, https, file
    std::string host;        // example.com
    int port;                // 80, 443, etc.
    
    Origin(const std::string& url);
    
    bool IsSameOrigin(const Origin& other) const;
    bool IsSameSite(const Origin& other) const;  // Same domain
    
    std::string ToString() const {
        return scheme + "://" + host + ":" + std::to_string(port);
    }
};

class SiteIsolationManager {
private:
    struct SiteInfo {
        std::string site;
        int renderer_process_id;
        bool is_isolated;
    };
    
    std::map<std::string, SiteInfo> site_processes_;
    
public:
    // Allocate a renderer process for a site
    int GetRendererProcessForSite(const std::string& site);
    
    // Verify if a frame can access another frame
    bool CanAccessFrame(
        const Origin& accessing_origin,
        const Origin& target_origin
    ) const;
    
    // Check if cross-origin fetch is allowed
    bool IsCrossOriginFetchAllowed(
        const Origin& requester,
        const Origin& target
    ) const;
};
```

## 2. Content Security Policy (CSP)

```cpp
// src/security/csp_engine.h
#pragma once

#include <string>
#include <vector>
#include <map>
#include <memory>

enum class CSPDirective {
    DEFAULT_SRC,
    SCRIPT_SRC,
    STYLE_SRC,
    IMG_SRC,
    FONT_SRC,
    CONNECT_SRC,
    FRAME_SRC,
    MEDIA_SRC,
    OBJECT_SRC,
    FORM_ACTION,
    FRAME_ANCESTORS,
    BASE_URI,
    REPORT_URI,
    UPGRADE_INSECURE_REQUESTS,
    BLOCK_ALL_MIXED_CONTENT
};

struct CSPSource {
    std::string directive;
    std::vector<std::string> allowed_hosts;  // 'self', *.example.com, https:
    bool allow_nonce = false;
    bool allow_hash = false;
    bool allow_unsafe_inline = false;
    bool allow_unsafe_eval = false;
    bool allow_strict_dynamic = false;
};

class CSPPolicy {
private:
    std::map<CSPDirective, CSPSource> directives_;
    bool report_only_ = false;
    std::string report_uri_;
    
public:
    void SetDirective(CSPDirective directive, const CSPSource& source);
    CSPSource GetDirective(CSPDirective directive) const;
    
    static CSPPolicy ParseFromHeader(const std::string& header);
    std::string ToHeaderValue() const;
    
    bool IsReportOnly() const { return report_only_; }
    std::string GetReportUri() const { return report_uri_; }
};

class CSPValidator {
private:
    CSPPolicy policy_;
    
    bool MatchesSource(const std::string& url, const CSPSource& source);
    bool IsValidNonce(const std::string& nonce);
    bool IsValidHash(const std::string& content, const std::string& hash);
    
public:
    CSPValidator(const CSPPolicy& policy);
    
    // Validation methods
    bool IsScriptAllowed(const std::string& script_content, const std::string& url);
    bool IsStyleAllowed(const std::string& style_content, const std::string& url);
    bool IsImageAllowed(const std::string& image_url);
    bool IsConnectAllowed(const std::string& target_url);
    bool IsFrameAllowed(const std::string& frame_url);
    
    // Violation reporting
    void ReportViolation(const std::string& blocked_resource, const std::string& reason);
};
```

## 3. Anti-XSS (Cross-Site Scripting)

```cpp
// src/security/xss_protection.h
#pragma once

#include <string>
#include <regex>
#include <vector>

class XSSFilter {
private:
    struct XSSPattern {
        std::regex pattern;
        std::string description;
    };
    
    std::vector<XSSPattern> dangerous_patterns_;
    
public:
    XSSFilter();
    
    // Sanitization
    std::string SanitizeHTML(const std::string& html);
    std::string SanitizeJavaScript(const std::string& javascript);
    std::string EscapeHTML(const std::string& text);
    
    // Detection
    bool ContainsXSSPayload(const std::string& content);
    std::vector<std::string> DetectXSSPatterns(const std::string& content);
    
private:
    void InitializePatterns();
    std::string RemoveDangerousTags(const std::string& html);
    std::string RemoveDangerousAttributes(const std::string& html);
    std::string RemoveEventHandlers(const std::string& html);
    std::string RemovePotentiallyDangerousProtocols(const std::string& html);
};
```

## 4. Anti-CSRF (Cross-Site Request Forgery)

```cpp
// src/security/csrf_protection.h
#pragma once

#include <string>
#include <map>
#include <random>

class CSRFTokenManager {
private:
    std::map<std::string, std::string> origin_tokens_;  // origin -> token
    std::random_device rd_;
    std::mt19937 generator_;
    
    std::string GenerateToken();
    void ValidateTokenOrigin(const std::string& token, const std::string& origin);
    
public:
    CSRFTokenManager();
    
    // Generate a CSRF token for an origin
    std::string GetOrCreateToken(const std::string& origin);
    
    // Validate a CSRF token
    bool ValidateToken(const std::string& token, const std::string& origin);
    
    // Refresh token (for sensitive operations)
    std::string RefreshToken(const std::string& origin);
    
    // Clear all tokens
    void ClearTokens();
};

class CSRFProtection {
private:
    CSRFTokenManager token_manager_;
    
public:
    // Check if a request should be protected
    bool ShouldProtectRequest(const std::string& method);
    
    // Validate incoming request
    bool ValidateRequest(
        const std::string& method,
        const std::string& origin,
        const std::string& csrf_token
    );
    
    // Add CSRF token to response
    void InjectCSRFToken(std::string& html, const std::string& token);
};
```

## 5. Sandboxing

```cpp
// src/security/sandbox.h
#pragma once

#include <string>
#include <vector>
#include <cstdint>

enum class SandboxPermission {
    // JavaScript execution
    ALLOW_SCRIPTS,
    
    // Navigation
    ALLOW_TOP_LEVEL_NAVIGATION,
    ALLOW_FORMS,
    
    // Plugin access
    ALLOW_PLUGINS,
    
    // Popup windows
    ALLOW_POPUPS,
    
    // Pointer lock
    ALLOW_POINTER_LOCK,
    
    // Geolocation
    ALLOW_GEOLOCATION,
    
    // Payments
    ALLOW_PAYMENT_REQUEST,
    
    // Full document presentation
    ALLOW_PRESENTATION
};

class SandboxPolicy {
private:
    uint32_t permissions_mask_ = 0;
    std::vector<std::string> allowed_origins_;
    
public:
    SandboxPolicy();
    
    void Allow(SandboxPermission permission);
    void Deny(SandboxPermission permission);
    bool IsAllowed(SandboxPermission permission) const;
    
    void AddAllowedOrigin(const std::string& origin);
    bool IsOriginAllowed(const std::string& origin) const;
    
    std::string ToSandboxAttribute() const;
};

class SandboxExecutor {
private:
    SandboxPolicy policy_;
    
public:
    SandboxExecutor(const SandboxPolicy& policy);
    
    // Execute script in sandbox
    bool ExecuteInSandbox(const std::string& script);
    
    // Create isolated frame
    std::string CreateSandboxedFrame(
        const std::string& html,
        const SandboxPolicy& policy
    );
};
```

## 6. Data Encryption

```cpp
// src/security/data_encryption.h
#pragma once

#include <string>
#include <vector>
#include <openssl/aes.h>

class DataEncryption {
private:
    unsigned char master_key_[32];  // 256-bit key
    
    std::string DeriveKey(const std::string& password);
    std::string GenerateIV();
    
public:
    DataEncryption();
    
    // Initialize with master key
    void InitializeMasterKey(const std::string& password);
    
    // Encryption/Decryption
    std::string Encrypt(const std::string& plaintext);
    std::string Decrypt(const std::string& ciphertext);
    
    // Passwords
    std::string HashPassword(const std::string& password);
    bool VerifyPassword(const std::string& password, const std::string& hash);
    
    // Secure string handling
    void SecureMemory(uint8_t* buffer, size_t size);
};
```

## 7. HTTPS/TLS Configuration

```cpp
// src/security/https_config.h
#pragma once

#include <string>
#include <vector>

class HTTPSConfig {
public:
    // Minimum TLS version
    enum class TLSVersion {
        TLS_1_0,
        TLS_1_1,
        TLS_1_2,  // Minimum recommended
        TLS_1_3   // Latest
    };
    
    struct Config {
        TLSVersion min_tls_version = TLSVersion::TLS_1_2;
        
        // Cipher suites (only strong ones)
        std::vector<std::string> cipher_suites = {
            "TLS_AES_256_GCM_SHA384",
            "TLS_CHACHA20_POLY1305_SHA256",
            "TLS_AES_128_GCM_SHA256"
        };
        
        // HSTS enabled
        bool enable_hsts = true;
        int hsts_max_age = 31536000;  // 1 year
        bool hsts_include_subdomains = true;
        
        // Certificate pinning
        bool enable_pinning = false;
        
        // OCSP stapling
        bool enable_ocsp_stapling = true;
    };
    
    static Config GetDefaultConfig();
};

class HTTPSEnforcer {
private:
    HTTPSConfig::Config config_;
    
public:
    HTTPSEnforcer();
    
    // Enforce HTTPS
    std::string UpgradeToHTTPS(const std::string& http_url);
    bool IsHTTPSRequired(const std::string& domain);
    
    // Validate TLS version
    bool ValidateTLSVersion(const std::string& tls_version);
    
    // Validate cipher suite
    bool ValidateCipherSuite(const std::string& cipher);
};
```

## 8. Security Manager (Integration)

```cpp
// src/security/security_manager.h
#pragma once

#include "origin.h"
#include "csp_engine.h"
#include "xss_protection.h"
#include "csrf_protection.h"
#include "sandbox.h"
#include "data_encryption.h"

class SecurityManager {
private:
    std::unique_ptr<SiteIsolationManager> site_isolation_;
    std::unique_ptr<CSPValidator> csp_validator_;
    std::unique_ptr<XSSFilter> xss_filter_;
    std::unique_ptr<CSRFProtection> csrf_protection_;
    std::unique_ptr<SandboxExecutor> sandbox_;
    std::unique_ptr<DataEncryption> encryption_;
    
public:
    SecurityManager();
    
    // Validate page load
    bool ValidatePageLoad(
        const std::string& url,
        const std::string& content_type,
        const CSPPolicy& csp_policy
    );
    
    // Sanitize content
    std::string SanitizeContent(const std::string& content);
    
    // Check permissions
    bool CheckPermission(
        const Origin& origin,
        const std::string& permission_name
    );
    
    // Manage user data
    void StoreEncryptedData(const std::string& key, const std::string& data);
    std::string RetrieveEncryptedData(const std::string& key);
    
    // Print security report
    void PrintSecurityReport();
};
```

## 9. Exemple d'Utilisation

```cpp
// main.cpp
#include "security/security_manager.h"

int main() {
    SecurityManager security;
    
    // Sanitize user input
    std::string user_input = "<script>alert('XSS')</script>";
    std::string safe = security.SanitizeContent(user_input);
    
    // Store encrypted data
    security.StoreEncryptedData("api_key", "secret123");
    std::string retrieved_key = security.RetrieveEncryptedData("api_key");
    
    // Check CSRF protection
    auto csrf_token = security.csrf_protection_->GetOrCreateToken("https://example.com");
    
    return 0;
}
```

---

**Bonnes Pratiques de Sécurité** :
1. Toujours utiliser HTTPS dans les contextes sensibles
2. Valider et nettoyer les entrées utilisateur
3. Ne jamais stocker les mots de passe en clair
4. Implementer CSP sur les pages web
5. Mettre à jour régulièrement les dépendances
6. Utiliser le sandboxing pour les contenus non fiables
7. Respecter la SOP (Same-Origin Policy)

**Voir aussi** : [Architecture Générale](ARCHITECTURE.md), [Gestion Réseau](NETWORK.md)
