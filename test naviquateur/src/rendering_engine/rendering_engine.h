#pragma once

#include <string>
#include <memory>
#include <vector>
#include <map>

/**
 * @file rendering_engine.h
 * @brief Interface principale du moteur de rendu
 * 
 * Combine tous les composants du moteur de rendu :
 * - HTML Parser
 * - CSS Engine
 * - Layout Engine
 * - Painter
 * - JavaScript Engine
 * - Compositor
 */

class DOMNode;
class HTMLParser;
class CSSEngine;
class LayoutEngine;
class Painter;
class JavaScriptEngine;
class Compositor;

struct CompositorFrame;

class RenderingEngine {
public:
    /**
     * Constructeur du moteur de rendu
     */
    RenderingEngine();
    
    /**
     * Destructeur
     */
    ~RenderingEngine();
    
    /**
     * Charge et analyse un document HTML
     * @param html_content Le contenu HTML à charger
     * @return true si le chargement a réussi
     */
    bool LoadHTML(const std::string& html_content);
    
    /**
     * Charge et applique les styles CSS
     * @param css_content Le contenu CSS
     * @return true si le chargement a réussi
     */
    bool LoadCSS(const std::string& css_content);
    
    /**
     * Exécute du code JavaScript
     * @param javascript Le code à exécuter
     * @return true si l'exécution a réussi
     */
    bool ExecuteScript(const std::string& javascript);
    
    /**
     * Effectue le rendu complet de la page
     * @param viewport_width Largeur de la fenêtre d'affichage
     * @param viewport_height Hauteur de la fenêtre d'affichage
     * @return Struct CompositorFrame contenant les données de rendu
     */
    CompositorFrame Render(
        float viewport_width = 1024,
        float viewport_height = 768
    );
    
    /**
     * Gère un événement de clic souris
     * @param x Coordonnée X du clic
     * @param y Coordonnée Y du clic
     */
    void HandleMouseClick(float x, float y);
    
    /**
     * Gère un événement de défilement
     * @param delta_y Montant du défilement vertical
     */
    void HandleScroll(float delta_y);
    
    /**
     * Gère la pression d'une touche
     * @param key Code de la touche
     * @param char_value Représentation texte de la touche
     */
    void HandleKeyPress(const std::string& key, const std::string& char_value);
    
    /**
     * Obtient le titre de la page courante
     */
    std::string GetPageTitle() const;
    
    /**
     * Invalide le cache de rendu (forcer un rendu complet)
     */
    void InvalidateLayout() { needs_layout_ = true; }
    void InvalidatePaint() { needs_paint_ = true; }
    
    /**
     * Obtient des statistiques de rendu
     */
    struct Stats {
        float parse_time_ms;
        float layout_time_ms;
        float paint_time_ms;
        float composite_time_ms;
        int dom_node_count;
        int layout_box_count;
    };
    Stats GetStatistics() const;

private:
    // Composants du pipeline de rendu
    std::unique_ptr<HTMLParser> html_parser_;
    std::unique_ptr<CSSEngine> css_engine_;
    std::unique_ptr<LayoutEngine> layout_engine_;
    std::unique_ptr<Painter> painter_;
    std::unique_ptr<JavaScriptEngine> js_engine_;
    std::unique_ptr<Compositor> compositor_;
    
    // État du rendu
    std::unique_ptr<DOMNode> dom_root_;
    bool needs_layout_ = false;
    bool needs_paint_ = false;
    bool needs_composite_ = false;
    
    // Statistiques
    mutable Stats stats_;
    
    /**
     * Recalcule le layout si nécessaire
     */
    void RecomputeLayout(float viewport_width, float viewport_height);
    
    /**
     * Recalcule les styles if needed
     */
    void RecomputeStyles();
    
    /**
     * Peint le document si necessary
     */
    void RepainDocument();
};

/**
 * Exemple d'utilisation :
 * 
 * RenderingEngine engine;
 * 
 * // Charger une page HTML
 * engine.LoadHTML("<html><body>Hello World!</body></html>");
 * 
 * // Charger du CSS
 * engine.LoadCSS("body { font-family: Arial; }");
 * 
 * // Effectuer le rendu
 * auto frame = engine.Render(1920, 1080);
 * 
 * // Afficher les statistiques
 * auto stats = engine.GetStatistics();
 * std::cout << "Layout time: " << stats.layout_time_ms << " ms" << std::endl;
 */
