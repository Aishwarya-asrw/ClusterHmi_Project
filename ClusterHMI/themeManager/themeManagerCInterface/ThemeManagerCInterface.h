#pragma once

#include <stdbool.h>
#include <stdint.h>

#if defined(OS_WINDOWS) && defined(THEME_MANAGER_C_INTERFACE_BUILD_SHARED)
#if defined(THEME_MANAGER_C_EXPORTS)
#define THEME_C_API __declspec(dllexport)
#else
#define THEME_C_API __declspec(dllimport)
#endif
#else
#define THEME_C_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

// Lifecycle & Configuration
THEME_C_API bool ThemeManager_LoadConfig(const char* path);

// Setters
THEME_C_API bool ThemeManager_SetActiveThemeByName(const char* themeName);
THEME_C_API bool ThemeManager_SetActiveThemeById(int32_t themeId);
THEME_C_API bool ThemeManager_SetActiveViewByName(const char* viewName);
THEME_C_API bool ThemeManager_SetActiveViewById(int32_t viewId);

// Getters for Root Properties
THEME_C_API const char* ThemeManager_GetDefaultTheme(void);
THEME_C_API int32_t ThemeManager_GetDefaultViewId(void);
THEME_C_API const char* ThemeManager_GetConfigPath(void);

// Getters for Active Selection
THEME_C_API const char* ThemeManager_GetActiveThemeName(void);
THEME_C_API int32_t ThemeManager_GetActiveThemeId(void);
THEME_C_API const char* ThemeManager_GetActiveViewName(void);
THEME_C_API int32_t ThemeManager_GetActiveViewId(void);

// Getters for Active Theme Properties
THEME_C_API const char* ThemeManager_GetThemeHighlightColor(void);
THEME_C_API const char* ThemeManager_GetThemeDisableColor(void);
THEME_C_API const char* ThemeManager_GetThemeNormalColor(void);
THEME_C_API const char* ThemeManager_GetThemeActiveColor(void);
THEME_C_API const char* ThemeManager_GetFontFamily(void);
THEME_C_API const char* ThemeManager_GetAssetsPath(void);
THEME_C_API const char* ThemeManager_GetUiLayoutResourcePath(void);
THEME_C_API bool ThemeManager_IsThemeSupported(void);

#ifdef __cplusplus
}
#endif