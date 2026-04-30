#pragma once

#include <string>
#include <memory>
#include <vector>
#include <map>
#include <functional>

/**
 * @file process_manager.h
 * @brief Gestionnaire de processus pour architecture multi-processus
 * 
 * Gère la création, le monitoring et la destruction des processus
 */

enum class ProcessType {
    BROWSER,        // Processus principal du navigateur
    RENDERER,       // Processus de rendu pour un onglet
    GPU,            // Processus GPU
    NETWORK,        // Service réseau
    UTILITY         // Autres services utilitaires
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
    
    int parent_process_id;
    std::vector<int> child_processes;
};

typedef std::function<void(int pid, ProcessState old_state, ProcessState new_state)> ProcessCallback;

class ProcessManager {
public:
    /**
     * Constructeur du gestionnaire de processus
     */
    ProcessManager();
    
    /**
     * Destructeur
     */
    ~ProcessManager();
    
    /**
     * Crée un nouveau processus
     * @param type Le type de processus à créer
     * @param command_line Options/arguments pour le processus
     * @return L'ID du processus créé
     */
    int CreateProcess(ProcessType type, const std::string& command_line = "");
    
    /**
     * Crée un processus de rendu
     * @return L'ID du processus créé
     */
    int CreateRendererProcess();
    
    /**
     * Crée un processus GPU
     * @return L'ID du processus créé
     */
    int CreateGPUProcess();
    
    /**
     * Crée un processus réseau
     * @return L'ID du processus créé
     */
    int CreateNetworkProcess();
    
    /**
     * Termine un processus de façon gracieuse ou forcée
     * @param pid L'ID du processus
     * @param graceful Si true, envoie un signal de termraison, sinon termine forcément
     */
    void TerminateProcess(int pid, bool graceful = true);
    
    /**
     * Termine tous les processus
     */
    void TerminateAllProcesses();
    
    /**
     * Regarde un processus pour détecter les changements d'état
     * @param pid L'ID du processus
     * @param callback Fonction appelée quand l'état change
     */
    void WatchProcess(int pid, ProcessCallback callback);
    
    /**
     * Arrête de regarder un processus
     * @param pid L'ID du processus
     */
    void UnwatchProcess(int pid);
    
    /**
     * Obtient les informations d'un processus
     * @param pid L'ID du processus
     * @return Struct ProcessInfo
     */
    ProcessInfo GetProcessInfo(int pid) const;
    
    /**
     * Obtient tous les processus
     * @return Vecteur de ProcessInfo
     */
    std::vector<ProcessInfo> GetAllProcesses() const;
    
    /**
     * Obtient tous les processus d'un type donné
     * @param type Le type de processus
     * @return Vecteur de ProcessInfo
     */
    std::vector<ProcessInfo> GetProcessesByType(ProcessType type) const;
    
    /**
     * Obtient l'usage total de mémoire
     */
    double GetTotalMemoryUsage() const;
    
    /**
     * Obtient le nombre total de processus
     */
    int GetProcessCount() const;
    
    /**
     * Affiche les statistiques d'utilisation des ressources
     */
    void PrintResourceUsage() const;
    
    /**
     * Affiche l'état de tous les processus
     */
    void PrintProcessList() const;
    
    /**
     * Obtient le nombre maximum de processus de rendu autorisé
     */
    static const int MAX_RENDERER_PROCESSES;

private:
    std::map<int, ProcessInfo> processes_;
    int next_process_id_;
    
    std::map<int, ProcessCallback> process_watchers_;
    
    struct ResourceMonitor {
        double total_memory_usage_mb;
        double total_cpu_usage;
        int process_count;
    } resource_monitor_;
    
    std::vector<int> renderer_process_pool_;
    
    void MonitorProcess(int pid);
    void HandleProcessCrash(int pid);
    void RestartProcess(int pid);
    void UpdateResourceMetrics();
};

/**
 * Exemple d'utilisation :
 * 
 * ProcessManager process_mgr;
 * 
 * // Créer un processus de rendu
 * int renderer_pid = process_mgr.CreateRendererProcess();
 * 
 * // Regarder le processus
 * process_mgr.WatchProcess(renderer_pid, [](int pid, auto old_state, auto new_state) {
 *     std::cout << "Process " << pid << " state changed" << std::endl;
 * });
 * 
 * // Obtenir les stats
 * std::cout << "Total memory: " << process_mgr.GetTotalMemoryUsage() << " MB" << std::endl;
 * 
 * // Afficher les processus
 * process_mgr.PrintProcessList();
 */
