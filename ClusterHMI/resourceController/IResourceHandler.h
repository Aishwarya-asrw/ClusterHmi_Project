#ifndef I_RESOURCE_HANDLER_H
#define I_RESOURCE_HANDLER_H

#include <string>
#include <cstdint>

class IResourceHandler {
public:
    virtual ~IResourceHandler() = default;

    // Executed on "resourceLoader" thread (protected by mutex)
    virtual bool loadRccFile(const std::string& filePath, int32_t id)   = 0;
    virtual bool loadLuaFile(const std::string& filePath, int32_t id)   = 0;
    virtual bool loadUnityFile(const std::string& filePath, int32_t id) = 0;

    // Executed on "configControler" thread (protected by mutex)
    virtual bool loadJsonFile(const std::string& filePath, int32_t id)  = 0;
};

#endif // I_RESOURCE_HANDLER_H