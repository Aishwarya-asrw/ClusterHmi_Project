#include "ThemeManagerCInterface.h"
#include "ThemeManager.h"
#include <string>

// Thread-local static buffers to keep returned const char* valid across calls
static thread_local std::string s_defaultTheme;
static thread_local std::string s_configPath;
static thread_local std::string s_activeThemeName;
static thread_local std::string s_activeViewName;
static thread_local std::string s_highlightColor;
static thread_local std::string s_disableColor;
static thread_local std::string s_normalColor;
static thread_local std::string s_activeColor;
static thread_local std::string s_fontFamily;
static thread_local std::string s_assetsPath;
static thread_local std::string s_uiLayoutPath;

extern "C" {

bool ThemeManager_LoadConfig(const char* path) {
    return ThemeManager::getInstance().loadConfig(path ? path : "");
}

bool ThemeManager_SetActiveThemeByName(const char* themeName) {
    if (!themeName) {
        return false;
    }
    return ThemeManager::getInstance().setActiveTheme(std::string(themeName));
}

bool ThemeManager_SetActiveThemeById(int32_t themeId) {
    return ThemeManager::getInstance().setActiveTheme(themeId);
}

bool ThemeManager_SetActiveViewByName(const char* viewName) {
    if (!viewName) {
        return false;
    }
    return ThemeManager::getInstance().setActiveView(std::string(viewName));
}

bool ThemeManager_SetActiveViewById(int32_t viewId) {
    return ThemeManager::getInstance().setActiveView(viewId);
}

const char* ThemeManager_GetDefaultTheme(void) {
    s_defaultTheme = ThemeManager::getInstance().getDefaultTheme();
    return s_defaultTheme.c_str();
}

int32_t ThemeManager_GetDefaultViewId(void) {
    return ThemeManager::getInstance().getDefaultViewId();
}

const char* ThemeManager_GetConfigPath(void) {
    s_configPath = ThemeManager::getInstance().getConfigPath();
    return s_configPath.c_str();
}

const char* ThemeManager_GetActiveThemeName(void) {
    s_activeThemeName = ThemeManager::getInstance().getActiveThemeName();
    return s_activeThemeName.c_str();
}

int32_t ThemeManager_GetActiveThemeId(void) {
    return ThemeManager::getInstance().getActiveThemeId();
}

const char* ThemeManager_GetActiveViewName(void) {
    s_activeViewName = ThemeManager::getInstance().getActiveViewName();
    return s_activeViewName.c_str();
}

int32_t ThemeManager_GetActiveViewId(void) {
    return ThemeManager::getInstance().getActiveViewId();
}

const char* ThemeManager_GetThemeHighlightColor(void) {
    s_highlightColor = ThemeManager::getInstance().getThemeHighlightColor();
    return s_highlightColor.c_str();
}

const char* ThemeManager_GetThemeDisableColor(void) {
    s_disableColor = ThemeManager::getInstance().getThemeDisableColor();
    return s_disableColor.c_str();
}

const char* ThemeManager_GetThemeNormalColor(void) {
    s_normalColor = ThemeManager::getInstance().getThemeNormalColor();
    return s_normalColor.c_str();
}

const char* ThemeManager_GetThemeActiveColor(void) {
    s_activeColor = ThemeManager::getInstance().getThemeActiveColor();
    return s_activeColor.c_str();
}

const char* ThemeManager_GetFontFamily(void) {
    s_fontFamily = ThemeManager::getInstance().getFontFamily();
    return s_fontFamily.c_str();
}

const char* ThemeManager_GetAssetsPath(void) {
    s_assetsPath = ThemeManager::getInstance().getAssetsPath();
    return s_assetsPath.c_str();
}

const char* ThemeManager_GetUiLayoutResourcePath(void) {
    s_uiLayoutPath = ThemeManager::getInstance().getUiLayoutResourcePath();
    return s_uiLayoutPath.c_str();
}

bool ThemeManager_IsThemeSupported(void) {
    return ThemeManager::getInstance().isThemeSupported();
}

}