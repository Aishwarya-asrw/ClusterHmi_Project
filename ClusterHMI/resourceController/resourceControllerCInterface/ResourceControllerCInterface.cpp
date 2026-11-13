#include "ResourceControllerCInterface.h"
#include "IResourceHandler.h"
#include "ResourceController.h"
#include <mutex>

namespace {

class CBridgeResourceHandler : public IResourceHandler {
public:
    void setCallbacks(ResourceLoadCallback rccCb,
                      ResourceLoadCallback luaCb,
                      ResourceLoadCallback unityCb,
                      ResourceLoadCallback jsonCb) {
        std::lock_guard<std::mutex> lock(m_cbMutex);
        m_rccCb   = rccCb;
        m_luaCb   = luaCb;
        m_unityCb = unityCb;
        m_jsonCb  = jsonCb;
    }

    bool loadRccFile(const std::string& filePath, int32_t id) override {
        ResourceLoadCallback cb = nullptr;
        {
            std::lock_guard<std::mutex> lock(m_cbMutex);
            cb = m_rccCb;
        }
        return cb ? cb(filePath.c_str(), id) : false;
    }

    bool loadLuaFile(const std::string& filePath, int32_t id) override {
        ResourceLoadCallback cb = nullptr;
        {
            std::lock_guard<std::mutex> lock(m_cbMutex);
            cb = m_luaCb;
        }
        return cb ? cb(filePath.c_str(), id) : false;
    }

    bool loadUnityFile(const std::string& filePath, int32_t id) override {
        ResourceLoadCallback cb = nullptr;
        {
            std::lock_guard<std::mutex> lock(m_cbMutex);
            cb = m_unityCb;
        }
        return cb ? cb(filePath.c_str(), id) : false;
    }

    bool loadJsonFile(const std::string& filePath, int32_t id) override {
        ResourceLoadCallback cb = nullptr;
        {
            std::lock_guard<std::mutex> lock(m_cbMutex);
            cb = m_jsonCb;
        }
        return cb ? cb(filePath.c_str(), id) : false;
    }

private:
    std::mutex m_cbMutex;
    ResourceLoadCallback m_rccCb   = nullptr;
    ResourceLoadCallback m_luaCb   = nullptr;
    ResourceLoadCallback m_unityCb = nullptr;
    ResourceLoadCallback m_jsonCb  = nullptr;
};

CBridgeResourceHandler& getBridgeHandler() {
    static CBridgeResourceHandler s_bridge;
    return s_bridge;
}

} // namespace

extern "C" {

void rc_registerCallbacks(ResourceLoadCallback onLoadRCC,
                          ResourceLoadCallback onLoadLua,
                          ResourceLoadCallback onLoadUnity,
                          ResourceLoadCallback onLoadJSON) {
    auto& bridge = getBridgeHandler();
    bridge.setCallbacks(onLoadRCC, onLoadLua, onLoadUnity, onLoadJSON);
    ResourceController::instance().setHandler(&bridge);
}

void rc_loadRCC(const char* filePath, int32_t id) {
    if (filePath) {
        ResourceController::instance().loadRCC(filePath, id);
    }
}

void rc_loadLua(const char* filePath, int32_t id) {
    if (filePath) {
        ResourceController::instance().loadLua(filePath, id);
    }
}

void rc_loadUnity(const char* filePath, int32_t id) {
    if (filePath) {
        ResourceController::instance().loadUnity(filePath, id);
    }
}

void rc_loadJSON(const char* filePath, int32_t id) {
    if (filePath) {
        ResourceController::instance().loadJSON(filePath, id);
    }
}

void rc_setThreadPriority(int32_t priority) {
    ResourceController::instance().setThreadPriority(priority);
}

} // extern "C"