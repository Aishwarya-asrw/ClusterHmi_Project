#ifndef RESOURCE_CONTROLLER_C_INTERFACE_H
#define RESOURCE_CONTROLLER_C_INTERFACE_H

#include <stdbool.h>
#include <stdint.h>

#if defined(_WIN32)
#if defined(RESOURCE_CONTROLLER_C_EXPORTS)
#define RC_C_API __declspec(dllexport)
#else
#define RC_C_API __declspec(dllimport)
#endif
#else
#define RC_C_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

// Callback signature invoked by background threads when loading files
typedef bool (*ResourceLoadCallback)(const char* filePath, int32_t id);

// Bind host callbacks (Lua / Unity) to receive delegated load calls
RC_C_API void rc_registerCallbacks(ResourceLoadCallback onLoadRCC,
                                   ResourceLoadCallback onLoadLua,
                                   ResourceLoadCallback onLoadUnity,
                                   ResourceLoadCallback onLoadJSON);

// The 5 Core APIs forwarded to ResourceController
RC_C_API void rc_loadRCC(const char* filePath, int32_t id);
RC_C_API void rc_loadLua(const char* filePath, int32_t id);
RC_C_API void rc_loadUnity(const char* filePath, int32_t id);
RC_C_API void rc_loadJSON(const char* filePath, int32_t id);
RC_C_API void rc_setThreadPriority(int32_t priority);

#ifdef __cplusplus
} // extern "C"
#endif

#endif // RESOURCE_CONTROLLER_C_INTERFACE_H