#include "ResourceController.h"

#if defined(OS_WINDOWS) || defined(_WIN32)
#include <windows.h>
#elif defined(OS_LINUX) || defined(__linux__) || defined(OS_QNX) || defined(__QNX__)
#include <pthread.h>
#include <sched.h>
#endif

ResourceController& ResourceController::instance() {
    static ResourceController s_instance;
    return s_instance;
}

ResourceController::~ResourceController() {
    if (m_resourceThread.joinable()) {
        m_resourceThread.join();
    }
    if (m_configThread.joinable()) {
        m_configThread.join();
    }
}

void ResourceController::setHandler(IResourceHandler* handler) {
    std::lock_guard<std::mutex> lock(m_appApiMutex);
    m_handler = handler;
}

// ============================================================
// The 5 Core APIs
// ============================================================

void ResourceController::loadRCC(const std::string& filePath, int32_t id) {
    enqueueResourceTask(ResourceTaskType::RCC, filePath, id);
}

void ResourceController::loadLua(const std::string& filePath, int32_t id) {
    enqueueResourceTask(ResourceTaskType::LUA, filePath, id);
}

void ResourceController::loadUnity(const std::string& filePath, int32_t id) {
    enqueueResourceTask(ResourceTaskType::UNITY, filePath, id);
}

void ResourceController::loadJSON(const std::string& filePath, int32_t id) {
    std::lock_guard<std::mutex> lock(m_configQueueMutex);
    m_configQueue.push({filePath, id});

    // Start "configControler" thread only if not already running
    if (!m_configThreadActive) {
        if (m_configThread.joinable()) {
            m_configThread.join();
        }
        m_configThreadActive = true;
        m_configThread = std::thread(&ResourceController::configControlerLoop, this);
        applyThreadConfig(m_configThread, "configControler", m_threadPriority.load());
    }
}

void ResourceController::setThreadPriority(int32_t priority) {
    m_threadPriority.store(priority);
}

// ============================================================
// Internal On-Demand Thread Management
// ============================================================

void ResourceController::enqueueResourceTask(ResourceTaskType type, const std::string& filePath, int32_t id) {
    std::lock_guard<std::mutex> lock(m_resourceQueueMutex);
    m_resourceQueue.push({type, filePath, id});

    // Start "resourceLoader" thread only if not already running
    if (!m_resourceThreadActive) {
        if (m_resourceThread.joinable()) {
            m_resourceThread.join();
        }
        m_resourceThreadActive = true;
        m_resourceThread = std::thread(&ResourceController::resourceLoaderLoop, this);
        applyThreadConfig(m_resourceThread, "resourceLoader", m_threadPriority.load());
    }
}

void ResourceController::resourceLoaderLoop() {
    while (true) {
        ResourceTask task;
        {
            std::lock_guard<std::mutex> lock(m_resourceQueueMutex);
            if (m_resourceQueue.empty()) {
                // Queue empty: mark inactive and stop thread immediately
                m_resourceThreadActive = false;
                return;
            }
            task = std::move(m_resourceQueue.front());
            m_resourceQueue.pop();
        }

        // Mutex locked until Application finishes loading the resource
        std::lock_guard<std::mutex> apiLock(m_appApiMutex);
        if (m_handler) {
            switch (task.type) {
            case ResourceTaskType::RCC:   m_handler->loadRccFile(task.filePath, task.id);   break;
            case ResourceTaskType::LUA:   m_handler->loadLuaFile(task.filePath, task.id);   break;
            case ResourceTaskType::UNITY: m_handler->loadUnityFile(task.filePath, task.id); break;
            }
        }
    }
}

void ResourceController::configControlerLoop() {
    while (true) {
        ConfigTask task;
        {
            std::lock_guard<std::mutex> lock(m_configQueueMutex);
            if (m_configQueue.empty()) {
                // Queue empty: mark inactive and stop thread immediately
                m_configThreadActive = false;
                return;
            }
            task = std::move(m_configQueue.front());
            m_configQueue.pop();
        }

        // Mutex locked until Application finishes loading the JSON config
        std::lock_guard<std::mutex> apiLock(m_appApiMutex);
        if (m_handler) {
            m_handler->loadJsonFile(task.filePath, task.id);
        }
    }
}

void ResourceController::applyThreadConfig(std::thread& t, const char* threadName, int32_t priority) {
    if (!t.joinable()) return;

#if defined(OS_WINDOWS) || defined(_WIN32)
    HANDLE handle = static_cast<HANDLE>(t.native_handle());
    wchar_t wName[64] = {0};
    for (size_t i = 0; i < 63 && threadName[i] != '\0'; ++i) {
        wName[i] = static_cast<wchar_t>(threadName[i]);
    }
    SetThreadDescription(handle, wName);

    // 0 = Inherit main thread priority (no change)
    if (priority > 0) {
        int winPrio = THREAD_PRIORITY_NORMAL;
        if (priority == 1)      winPrio = THREAD_PRIORITY_BELOW_NORMAL;
        else if (priority == 2) winPrio = THREAD_PRIORITY_NORMAL;
        else if (priority == 3) winPrio = THREAD_PRIORITY_ABOVE_NORMAL;
        else if (priority >= 4) winPrio = THREAD_PRIORITY_TIME_CRITICAL;
        SetThreadPriority(handle, winPrio);
    }

#elif defined(OS_LINUX) || defined(__linux__) || defined(OS_QNX) || defined(__QNX__)
    pthread_t handle = t.native_handle();
    pthread_setname_np(handle, threadName);

    // 0 = Inherit main thread priority (no change)
    if (priority > 0) {
        int policy = SCHED_OTHER;
        sched_param param{};
        int minPrio = sched_get_priority_min(policy);
        int maxPrio = sched_get_priority_max(policy);

        if (priority == 1)      param.sched_priority = minPrio;
        else if (priority == 2) param.sched_priority = (minPrio + maxPrio) / 2;
        else if (priority == 3) param.sched_priority = maxPrio;
        else if (priority >= 4) {
            policy = SCHED_RR;
            param.sched_priority = sched_get_priority_max(SCHED_RR);
        }
        pthread_setschedparam(handle, policy, &param);
    }
#endif
}