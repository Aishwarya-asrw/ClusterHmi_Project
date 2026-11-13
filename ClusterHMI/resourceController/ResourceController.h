#ifndef RESOURCE_CONTROLLER_H
#define RESOURCE_CONTROLLER_H

#include "IResourceHandler.h"
#include <string>
#include <queue>
#include <thread>
#include <mutex>
#include <atomic>
#include <cstdint>

enum class ResourceTaskType {
    RCC,
    LUA,
    UNITY
};

struct ResourceTask {
    ResourceTaskType type;
    std::string filePath;
    int32_t id;
};

struct ConfigTask {
    std::string filePath;
    int32_t id;
};

class ResourceController {
public:
    static ResourceController& instance();

    // Bind Application class implementing IResourceHandler
    void setHandler(IResourceHandler* handler);

    // ========================================================
    // The 5 Core APIs
    // ========================================================
    void loadRCC(const std::string& filePath, int32_t id);
    void loadLua(const std::string& filePath, int32_t id);
    void loadUnity(const std::string& filePath, int32_t id);
    void loadJSON(const std::string& filePath, int32_t id);
    void setThreadPriority(int32_t priority);

private:
    ResourceController() = default;
    ~ResourceController();
    ResourceController(const ResourceController&) = delete;
    ResourceController& operator=(const ResourceController&) = delete;

    void enqueueResourceTask(ResourceTaskType type, const std::string& filePath, int32_t id);
    void resourceLoaderLoop();
    void configControlerLoop();

    static void applyThreadConfig(std::thread& t, const char* threadName, int32_t priority);

private:
    IResourceHandler* m_handler = nullptr;

    // 0 = Inherit main thread priority (default), 1=Low, 2=Normal, 3=High, 4=Realtime
    std::atomic<int32_t> m_threadPriority{0};

    // Mutex serializing calls to Application loading APIs
    std::mutex m_appApiMutex;

    // Thread 1: "resourceLoader" (On-demand lifecycle)
    std::thread m_resourceThread;
    std::mutex m_resourceQueueMutex;
    std::queue<ResourceTask> m_resourceQueue;
    bool m_resourceThreadActive = false;

    // Thread 2: "configControler" (On-demand lifecycle)
    std::thread m_configThread;
    std::mutex m_configQueueMutex;
    std::queue<ConfigTask> m_configQueue;
    bool m_configThreadActive = false;
};

#endif // RESOURCE_CONTROLLER_H