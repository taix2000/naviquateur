# Architecture Multi-Processus - Documentation Technique

## 🔄 Vue d'Ensemble

L'architecture multi-processus de Naviquateur est inspirée des navigateurs modernes comme Chromium. Elle offre isolation, stabilité et meilleure utilisation des ressources.

## 📊 Hiérarchie des Processus

```
┌────────────────────────────────────────┐
│      Browser Main Process (PID 1000)   │
│  - Gestion des fenêtres                │
│  - Gestion des profils                 │
│  - Gestion des extensions              │
└────────────────┬───────────────────────┘
                 │
    ┌────────────┼────────────┬──────────┐
    │            │            │          │
┌───▼──┐    ┌───▼──┐    ┌────▼───┐  ┌──▼────┐
│Render│    │Render│    │GPU     │  │Network│
│(PID  │    │(PID  │    │(PID    │  │(PID   │
│1001) │    │1002) │    │1003)   │  │1004)  │
└──────┘    └──────┘    └────────┘  └───────┘
```

## 1. Process Manager

```cpp
// src/multiprocess/process_manager.h
#pragma once

#include <memory>
#include <vector>
#include <map>
#include <string>
#include <functional>

enum class ProcessType {
    BROWSER,        // Main process
    RENDERER,       // Rendering engine
    GPU,            // GPU acceleration
    NETWORK,        // Network requests
    UTILITY         // Other utilities (plugins, etc.)
};

enum class ProcessState {
    LAUNCHING,
    RUNNING,
    HANGING,
    CRASHED,
    TERMINATING,
    TERMINATED
};

struct ProcessInfo {
    int process_id;
    ProcessType type;
    ProcessState state;
    
    std::string creation_time;
    double memory_usage_mb;
    double cpu_usage_percent;
    
    int parent_process_id = -1;
    std::vector<int> child_processes;
};

typedef std::function<void(int pid, const std::string&)> ProcessCallback;

class ProcessManager {
private:
    std::map<int, ProcessInfo> processes_;
    int next_process_id_ = 1001;
    
    // Process monitoring
    std::map<int, ProcessCallback> process_watchers_;
    
    // Resource monitoring
    struct ResourceMonitor {
        double total_memory_usage_mb = 0;
        double total_cpu_usage = 0;
        int process_count = 0;
    } resource_monitor_;
    
    // Process pool
    std::vector<int> renderer_process_pool_;
    const int MAX_RENDERER_PROCESSES = 10;
    
    void MonitorProcess(int pid);
    void HandleProcessCrash(int pid);
    void RestartProcess(int pid);
    void UpdateResourceMetrics();
    
public:
    ProcessManager();
    ~ProcessManager();
    
    // Create processes
    int CreateProcess(ProcessType type, const std::string& command_line = "");
    int CreateRendererProcess();
    
    // Terminate processes
    void TerminateProcess(int pid, bool graceful = true);
    void TerminateAllProcesses();
    
    // Monitor processes
    void WatchProcess(int pid, ProcessCallback callback);
    void UnwatchProcess(int pid);
    
    // Get process info
    ProcessInfo GetProcessInfo(int pid);
    std::vector<ProcessInfo> GetAllProcesses();
    std::vector<ProcessInfo> GetProcessesByType(ProcessType type);
    
    // Resource management
    double GetTotalMemoryUsage() const { return resource_monitor_.total_memory_usage_mb; }
    int GetProcessCount() const { return resource_monitor_.process_count; }
    void PrintResourceUsage();
};
```

## 2. IPC (Inter-Process Communication)

```cpp
// src/multiprocess/ipc.h
#pragma once

#include <string>
#include <vector>
#include <map>
#include <functional>
#include <memory>
#include <queue>

// Message types
enum class MessageType {
    // Navigation
    MSG_NAVIGATE,
    MSG_NAVIGATION_COMPLETE,
    
    // DOM/Rendering
    MSG_DOM_CHANGED,
    MSG_RENDER_FRAME,
    MSG_PAINT,
    
    // Input
    MSG_KEY_EVENT,
    MSG_MOUSE_EVENT,
    MSG_SCROLL_EVENT,
    
    // Network
    MSG_FETCH_URL,
    MSG_RESPONSE_RECEIVED,
    
    // JavaScript execution
    MSG_EXECUTE_SCRIPT,
    MSG_SCRIPT_RESULT,
    
    // Extensions
    MSG_EXTENSION_MESSAGE,
    
    // System
    MSG_SHUTDOWN,
    MSG_PING,
    MSG_PONG
};

struct Message {
    int sender_pid;
    int receiver_pid;
    MessageType type;
    std::map<std::string, std::string> params;
    std::vector<uint8_t> data;
    
    uint64_t message_id = 0;
    bool requires_response = false;
};

typedef std::function<void(const Message&)> MessageHandler;

class IPCChannel {
private:
    int sender_pid_;
    int receiver_pid_;
    
    std::queue<Message> message_queue_;
    std::map<MessageType, MessageHandler> handlers_;
    
    void SerializeMessage(const Message& msg, std::vector<uint8_t>& buffer);
    Message DeserializeMessage(const std::vector<uint8_t>& buffer);
    
public:
    IPCChannel(int sender_pid, int receiver_pid);
    
    // Send message
    void SendMessage(const Message& msg);
    void SendMessageSync(const Message& msg, Message& response);
    
    // Message handling
    void RegisterHandler(MessageType type, MessageHandler handler);
    void ProcessMessages();
    
    // Get peer process ID
    int GetRemoteProcessId() const { return receiver_pid_; }
};

class IPCBroker {
private:
    std::map<int, std::unique_ptr<IPCChannel>> channels_;
    std::map<int, int> process_to_channel_;  // pid -> channel_id
    
public:
    IPCBroker();
    
    // Channel management
    IPCChannel* CreateChannel(int sender_pid, int receiver_pid);
    IPCChannel* GetChannel(int sender_pid, int receiver_pid);
    void DestroyChannel(int sender_pid, int receiver_pid);
    
    // Broadcast message
    void BroadcastMessage(const Message& msg, ProcessType recipient_type);
    
    // Route message
    void RouteMessage(const Message& msg);
};
```

## 3. Renderer Process

```cpp
// src/multiprocess/renderer_process.h
#pragma once

#include "ipc.h"
#include "../rendering_engine/rendering_engine.h"
#include <memory>

class RendererProcess {
private:
    int process_id_;
    std::unique_ptr<IPCChannel> ipc_channel_;
    std::unique_ptr<RenderingEngine> rendering_engine_;
    
    std::string current_url_;
    std::string page_title_;
    
    // Message handlers
    void OnNavigate(const Message& msg);
    void OnExecuteScript(const Message& msg);
    void OnInputEvent(const Message& msg);
    
    // Rendering
    void OnRenderFrame();
    
public:
    RendererProcess(int process_id, int browser_pid);
    ~RendererProcess();
    
    // Navigation
    void Navigate(const std::string& url);
    void Stop();
    void Reload();
    
    // Scripting
    void ExecuteScript(const std::string& script);
    
    // Input handling
    void HandleMouseEvent(float x, float y, const std::string& event_type);
    void HandleKeyEvent(const std::string& key, const std::string& event_type);
    void HandleScroll(float delta_y);
    
    // Rendering
    void RequestFrame();
    
    // Getters
    int GetProcessId() const { return process_id_; }
    std::string GetURL() const { return current_url_; }
    std::string GetTitle() const { return page_title_; }
};
```

## 4. Browser Main Process

```cpp
// src/multiprocess/browser_main_process.h
#pragma once

#include "process_manager.h"
#include "renderer_process.h"
#include <memory>
#include <vector>

struct Tab {
    int tab_id;
    int renderer_process_id;
    std::string url;
    std::string title;
    bool is_active;
};

struct BrowserWindow {
    int window_id;
    std::vector<Tab> tabs;
    int active_tab_index;
    
    float width, height;  // Window size
};

class BrowserMainProcess {
private:
    int process_id_;
    std::unique_ptr<ProcessManager> process_manager_;
    std::unique_ptr<IPCBroker> ipc_broker_;
    
    std::vector<BrowserWindow> windows_;
    std::map<int, std::unique_ptr<RendererProcess>> renderer_processes_;
    
    // Crash handling
    std::map<int, int> crash_counts_;  // pid -> crash count
    const int MAX_CRASH_COUNT = 3;
    
    void CreateDefaultRendererProcesses();
    void HandleRendererCrash(int renderer_pid);
    void HandleNetworkResponse(const Message& msg);
    
public:
    BrowserMainProcess();
    ~BrowserMainProcess();
    
    // Window management
    int CreateWindow(float width, float height);
    void DestroyWindow(int window_id);
    BrowserWindow& GetWindow(int window_id);
    
    // Tab management
    int CreateTab(int window_id, const std::string& url = "about:blank");
    void CloseTab(int window_id, int tab_index);
    void ActivateTab(int window_id, int tab_index);
    
    // Navigation
    void Navigate(int window_id, int tab_index, const std::string& url);
    
    // Message handling
    void OnMessage(const Message& msg);
    
    // Resource cleanup
    void Shutdown();
    
    // Process main loop
    int Run();
};
```

## 5. GPU Process

```cpp
// src/multiprocess/gpu_process.h
#pragma once

#include "ipc.h"
#include <memory>
#include <vector>

struct CompositorFrame;
struct DrawCommand;

class GPUProcess {
private:
    int process_id_;
    std::unique_ptr<IPCChannel> ipc_channel_;
    
    // GPU resources
    struct GPUBuffer {
        uint32_t buffer_id;
        uint32_t texture_id;
        void* mapped_memory;
    };
    
    std::vector<GPUBuffer> gpu_buffers_;
    
public:
    GPUProcess(int process_id, int browser_pid);
    ~GPUProcess();
    
    // Rendering
    void RenderCompositorFrame(const CompositorFrame& frame);
    void CreateSharedBuffer(int width, int height);
    void UpdateBuffer(uint32_t buffer_id, const std::vector<uint8_t>& data);
    
    // Get frame for display
    std::vector<uint32_t> GetFrameBuffer();
    
    // Resource management
    void FreeBuffer(uint32_t buffer_id);
    void PrintGPUStats();
};
```

## 6. Network Service Process

```cpp
// src/multiprocess/network_process.h
#pragma once

#include "ipc.h"
#include "../network/network_service.h"
#include <memory>

class NetworkProcess {
private:
    int process_id_;
    std::unique_ptr<IPCChannel> ipc_channel_;
    std::unique_ptr<NetworkService> network_service_;
    
    void OnFetchURL(const Message& msg);
    void OnSetCookie(const Message& msg);
    
public:
    NetworkProcess(int process_id, int browser_pid);
    ~NetworkProcess();
    
    // Network operations
    void FetchURL(const std::string& url, int tab_id);
    void SetCookie(const std::string& cookie_header, const std::string& url);
    
    void PrintNetworkStats();
};
```

## 7. Gestion des Crashs

```cpp
// src/multiprocess/crash_handler.h
#pragma once

#include <string>
#include <vector>

struct CrashReport {
    int process_id;
    std::string process_type;
    std::string timestamp;
    
    std::string crash_reason;
    std::vector<std::string> stack_trace;
    
    std::map<std::string, std::string> system_info;
};

class CrashHandler {
private:
    std::vector<CrashReport> crash_history_;
    const std::string crash_dump_dir_ = "~/.naviquateur/crashes";
    
    void GenerateCrashDump(const CrashReport& report);
    void SendCrashReport(const CrashReport& report);
    
public:
    CrashHandler();
    
    // Report a crash
    void ReportCrash(int pid, const std::string& reason);
    
    // Get crash information
    CrashReport GetLastCrash();
    std::vector<CrashReport> GetCrashHistory();
    
    // Clear crash reports
    void ClearHistory();
};
```

## 8. Exemple d'Utilisation

```cpp
// main.cpp
#include "multiprocess/browser_main_process.h"

int main() {
    // Create and run browser
    auto browser = std::make_unique<BrowserMainProcess>();
    
    // Create a window
    int window_id = browser->CreateWindow(1024, 768);
    
    // Create a tab
    int tab_id = browser->CreateTab(window_id, "https://example.com");
    
    // Navigate to a URL
    browser->Navigate(window_id, 0, "https://www.google.com");
    
    // Run the browser
    int exit_code = browser->Run();
    
    return exit_code;
}
```

---

**Avantages architecturaux** :
1. **Isolation** : Chaque onglet dans son propre processus
2. **Stabilité** : Un crash d'onglet n'affecte pas les autres
3. **Performance** : Meilleure utilisation des cœurs multi-processeurs
4. **Sécurité** : Sandboxing au niveau du processus
5. **Responsivité** : Le processus principal ne bloque jamais
6. **Gestion des ressources** : Possibilité de limiter la mémoire par processus

**Voir aussi** : [Architecture Générale](ARCHITECTURE.md)
