# Moteur de Rendu - Documentation Technique

## 🎨 Vue d'Ensemble

Le moteur de rendu est le cœur de Naviquateur. Il transforme le HTML, CSS et JavaScript en pixels affichés à l'écran.

## 🏗️ Pipeline de Rendu

```
HTML Input
    ↓
┌─────────────────────────────┐
│   1. HTML Parsing           │ → DOM Tree
└─────────────────────────────┘
    ↓
┌─────────────────────────────┐
│   2. CSS Styling            │ → CSSOM
└─────────────────────────────┘
    ↓
┌─────────────────────────────┐
│   3. Render Tree Creation   │ → Layout Tree
└─────────────────────────────┘
    ↓
┌─────────────────────────────┐
│   4. Layout Calculation     │ → Bounding Boxes
└─────────────────────────────┘
    ↓
┌─────────────────────────────┐
│   5. Paint                  │ → Draw Commands
└─────────────────────────────┘
    ↓
┌─────────────────────────────┐
│   6. Compositing            │ → Composite Frame
└─────────────────────────────┘
    ↓
Screen Output
```

## 1. HTML Parser

```cpp
// src/rendering_engine/html_parser.h
#pragma once

#include <string>
#include <memory>
#include <vector>

class DOMNode {
public:
    enum class NodeType {
        ELEMENT,
        TEXT,
        COMMENT,
        DOCUMENT,
        DOCUMENT_FRAGMENT
    };
    
    std::string tag_name;
    NodeType type;
    std::map<std::string, std::string> attributes;
    std::string text_content;
    std::vector<std::unique_ptr<DOMNode>> children;
    DOMNode* parent;
    
    void AppendChild(std::unique_ptr<DOMNode> child);
    void RemoveChild(DOMNode* child);
    std::string GetAttribute(const std::string& name);
    void SetAttribute(const std::string& name, const std::string& value);
};

class HTMLParser {
private:
    std::string html_content_;
    size_t current_pos_;
    
    void ParseDocument();
    std::unique_ptr<DOMNode> ParseElement();
    void ParseAttributes(DOMNode& node);
    std::string ParseTagName();
    std::string ParseAttribute();
    
public:
    std::unique_ptr<DOMNode> Parse(const std::string& html);
    
private:
    bool IsWhitespace(char c);
    void SkipWhitespace();
    char Peek();
    char Consume();
};
```

## 2. CSS Parser et Styling

```cpp
// src/rendering_engine/css_engine.h
#pragma once

#include "html_parser.h"
#include <map>
#include <vector>

struct CSSProperty {
    std::string name;
    std::string value;
};

struct CSSRule {
    std::string selector;
    std::vector<CSSProperty> properties;
    int specificity = 0;  // Specificity score
};

struct ComputedStyles {
    float width = 0;
    float height = 0;
    float margin_top = 0;
    float margin_right = 0;
    float margin_bottom = 0;
    float margin_left = 0;
    float padding_top = 0;
    float padding_right = 0;
    float padding_bottom = 0;
    float padding_left = 0;
    
    std::string display = "block";  // block, inline, inline-block, flex, grid
    std::string position = "static";  // static, absolute, relative, fixed
    
    uint32_t color = 0x000000;
    uint32_t background_color = 0xFFFFFF;
    std::string font_family = "Arial";
    float font_size = 16.0f;
    float line_height = 1.2f;
    
    std::string text_align = "left";
    std::string border_style = "none";
    float border_width = 0;
    uint32_t border_color = 0x000000;
    
    float z_index = 0;
    float opacity = 1.0f;
};

class CSSParser {
private:
    std::vector<CSSRule> rules_;
    
public:
    void ParseStylesheet(const std::string& css);
    std::vector<CSSProperty> ParseRuleProperties(const std::string& rule_body);
};

class CSSEngine {
private:
    CSSParser parser_;
    std::vector<CSSRule> loaded_rules_;
    
public:
    void LoadStyles(const std::vector<CSSRule>& rules);
    ComputedStyles ComputeStyle(const DOMNode& node);
    
private:
    bool SelectorMatches(const std::string& selector, const DOMNode& node);
    int CalculateSpecificity(const std::string& selector);
};
```

## 3. Layout Engine

```cpp
// src/rendering_engine/layout_engine.h
#pragma once

#include "css_engine.h"

struct LayoutBox {
    float x;
    float y;
    float width;
    float height;
    
    struct {
        float top, right, bottom, left;
    } margin, padding, border;
    
    bool is_inline;
    std::vector<std::unique_ptr<LayoutBox>> children;
};

class LayoutEngine {
private:
    struct Container {
        float width;
        float height;
        std::vector<LayoutBox*> children;
    };
    
    std::unique_ptr<LayoutBox> root_box_;
    
public:
    std::unique_ptr<LayoutBox> CalculateLayout(
        const DOMNode& root,
        const CSSEngine& css_engine,
        float viewport_width = 1024,
        float viewport_height = 768
    );
    
private:
    std::unique_ptr<LayoutBox> CreateLayoutTree(
        const DOMNode& node,
        const ComputedStyles& styles
    );
    
    void CalculateBlockLayout(LayoutBox& box, const Container& container);
    void CalculateInlineLayout(LayoutBox& box, const Container& container);
    void CalculateFlexLayout(LayoutBox& box, const Container& container);
    void CalculateGridLayout(LayoutBox& box, const Container& container);
    
    void ApplyMarginCollapsing(LayoutBox& box);
    void ApplyBoxModel(LayoutBox& box, const ComputedStyles& styles);
};
```

## 4. Paint et Rendering

```cpp
// src/rendering_engine/painter.h
#pragma once

#include "layout_engine.h"
#include <vector>

enum class CommandType {
    DRAW_RECT,
    DRAW_TEXT,
    DRAW_IMAGE,
    CLIP_RECT,
    SAVE_STATE,
    RESTORE_STATE
};

struct DrawCommand {
    CommandType type;
    
    // Pour DRAW_RECT
    float x, y, width, height;
    uint32_t fill_color;
    uint32_t stroke_color;
    float stroke_width;
    
    // Pour DRAW_TEXT
    std::string text;
    std::string font_family;
    float font_size;
    uint32_t text_color;
    
    // Pour DRAW_IMAGE
    std::string image_url;
};

class Painter {
private:
    std::vector<DrawCommand> draw_list_;
    
    struct PaintContext {
        float offset_x = 0;
        float offset_y = 0;
        std::vector<float> clip_rects;
    };
    
public:
    std::vector<DrawCommand> Paint(const LayoutBox& layout_root);
    
private:
    void PaintBox(
        const LayoutBox& box,
        PaintContext& context,
        const ComputedStyles& styles
    );
    
    void PaintBoxBackground(
        const LayoutBox& box,
        const ComputedStyles& styles
    );
    
    void PaintBoxBorder(
        const LayoutBox& box,
        const ComputedStyles& styles
    );
    
    void PaintChildren(
        const LayoutBox& box,
        PaintContext& context
    );
};
```

## 5. JavaScript Engine Integration

```cpp
// src/rendering_engine/js_engine.h
#pragma once

#include "html_parser.h"
#include <v8.h>
#include <memory>

class JavaScriptEngine {
private:
    std::unique_ptr<v8::Platform> platform_;
    v8::Isolate* isolate_;
    std::unique_ptr<v8::Global<v8::Context>> context_;
    DOMNode* dom_root_;
    
    void InitializeGlobalObjects();
    
public:
    JavaScriptEngine();
    ~JavaScriptEngine();
    
    void SetDOM(DOMNode* root);
    v8::Local<v8::Value> ExecuteScript(const std::string& script);
    v8::Local<v8::Value> CallFunction(
        const std::string& function_name,
        const std::vector<v8::Local<v8::Value>>& args
    );
    
    // DOM API
    void ExposeDOM();
    static void GetElementById(const v8::FunctionCallbackInfo<v8::Value>& args);
    static void QuerySelector(const v8::FunctionCallbackInfo<v8::Value>& args);
    static void SetTextContent(const v8::FunctionCallbackInfo<v8::Value>& args);
    
private:
    void ThrowException(const std::string& message);
};
```

## 6. Compositing et Optimization

```cpp
// src/rendering_engine/compositor.h
#pragma once

#include <vector>
#include <memory>

struct Layer {
    float x, y;
    float width, height;
    std::vector<DrawCommand> draw_commands;
    bool is_opaque;
    float opacity;
};

struct CompositorFrame {
    std::vector<std::unique_ptr<Layer>> layers;
    float scale_factor = 1.0f;
};

class Compositor {
private:
    std::vector<std::unique_ptr<Layer>> cached_layers_;
    bool needs_recomposite_ = true;
    
public:
    CompositorFrame CreateFrame(const std::vector<DrawCommand>& draw_commands);
    
private:
    std::vector<std::unique_ptr<Layer>> BuildLayerHierarchy(
        const std::vector<DrawCommand>& commands
    );
    
    void OptimizeLayers(std::vector<std::unique_ptr<Layer>>& layers);
};
```

## 7. Rendering Main Entry Point

```cpp
// src/rendering_engine/rendering_engine.h
#pragma once

#include "html_parser.h"
#include "css_engine.h"
#include "layout_engine.h"
#include "painter.h"
#include "js_engine.h"
#include "compositor.h"
#include "painter.h"

class RenderingEngine {
private:
    std::unique_ptr<HTMLParser> html_parser_;
    std::unique_ptr<CSSEngine> css_engine_;
    std::unique_ptr<LayoutEngine> layout_engine_;
    std::unique_ptr<Painter> painter_;
    std::unique_ptr<JavaScriptEngine> js_engine_;
    std::unique_ptr<Compositor> compositor_;
    
    std::unique_ptr<DOMNode> dom_root_;
    std::unique_ptr<LayoutBox> layout_root_;
    
public:
    RenderingEngine();
    ~RenderingEngine();
    
    // Main rendering pipeline
    void LoadHTML(const std::string& html_content);
    void LoadCSS(const std::string& css_content);
    void ExecuteScript(const std::string& javascript);
    CompositorFrame Render(float viewport_width = 1024, float viewport_height = 768);
    
    // Event handling
    void HandleClick(float x, float y);
    void HandleScroll(float delta_y);
    void HandleInputKeypress(const std::string& key, const std::string& char_value);
    
private:
    void RecomputeLayout(float viewport_width, float viewport_height);
    void InvalidateLayout();
    void InvalidatePaint();
};
```

## 8. Exemple d'Utilisation

```cpp
// main.cpp
#include "rendering_engine.h"

int main() {
    RenderingEngine engine;
    
    // Charger une page web
    std::string html = R"(
        <!DOCTYPE html>
        <html>
        <head>
            <style>
                body { font-family: Arial; background-color: white; }
                h1 { color: #333; }
                .container { width: 80%; margin: 0 auto; padding: 20px; }
            </style>
        </head>
        <body>
            <div class="container">
                <h1>Bienvenue dans Naviquateur</h1>
                <p>Moteur de rendu haute performance</p>
            </div>
        </body>
        </html>
    )";
    
    engine.LoadHTML(html);
    
    // Rendre la page
    auto frame = engine.Render(1024, 768);
    
    // Envoyer au GPU pour affichage
    // gpu_device.Present(frame);
    
    return 0;
}
```

---

**Optimisations de Performance** :
1. Event-driven rendering (render only when needed)
2. Dirty rectangle tracking
3. Layer caching
4. GPU acceleration
5. Virtual scrolling pour les longues listes

**Voir aussi** : [Architecture Générale](ARCHITECTURE.md)
