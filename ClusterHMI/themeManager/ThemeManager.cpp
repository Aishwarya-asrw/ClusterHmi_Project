#include "ThemeManager.h"
#include <fstream>
#include <algorithm>
#include <filesystem>
#include <nlohmann/json.hpp>

#if defined(OS_WINDOWS)
#include <windows.h>
#elif defined(OS_LINUX)
#include <unistd.h>
#include <limits.h>
#elif defined(OS_QNX)
#include <sys/types.h>
#include <unistd.h>
#endif

#include "Logger.h"

using json = nlohmann::json;
namespace fs = std::filesystem;

ThemeManager& ThemeManager::getInstance() {
    static ThemeManager instance;
    return instance;
}

ThemeManager::ThemeManager() {

}

void ThemeManager::setConfigPath(const std::string& path) {
    m_configPath = path;
}

std::string ThemeManager::getExecutableDir() const {
#if defined(OS_WINDOWS)
    char buffer[MAX_PATH];
    GetModuleFileNameA(NULL, buffer, MAX_PATH);
    return fs::path(buffer).parent_path().string();
#elif defined(OS_LINUX)
    char buffer[PATH_MAX];
    ssize_t count = readlink("/proc/self/exe", buffer, PATH_MAX);
    if (count != -1) return fs::path(std::string(buffer, count)).parent_path().string();
#elif defined(OS_QNX)
    char buffer[1024];
    if (readlink("/proc/self/exefile", buffer, sizeof(buffer) - 1) != -1) return fs::path(buffer).parent_path().string();
#endif
    return fs::current_path().string();
}

void ThemeManager::applyFallbackDefaults() {
    m_defaultTheme = "defaultImage";
    m_defaultViewId = 1;
    m_activeThemeId = 3;
    m_activeThemeName = "defaultImage";
    m_themeHighlightColor = "#00AEEF";
    m_themeDisableColor = "#404040";
    m_themeNormalColor = "#FFFFFF";
    m_themeActiveColor = "#00FF00";
    m_fontFamily = "arial";
    m_assetsPath = "defaultImage";
    m_uiLayoutResourcePath = "classic";
    m_supportedViews = {1, 2, 3};
    m_isSupported = true;
    m_activeViewId = 1;
    m_activeViewName = "twoDial";
}

bool ThemeManager::loadConfig(const std::string& path) {
    LOG_INFO("ThemeManager::loadConfig",path);
    m_configPath = path;
    std::string targetPath = path.empty() ? (fs::path(getExecutableDir()) / "themeConfig.json").string() : path;

    std::ifstream file(targetPath);
    if (!file.is_open()) {
        LOG_INFO("ThemeManager::loadConfig failed | path: [" + path
                 + "] | exists: " + std::to_string(std::filesystem::exists(path))
                 + " | errno: " + std::string(std::strerror(errno)));
        applyFallbackDefaults();
        return false;
    }

    try {
        json root = json::parse(file);

        m_views.clear();
        m_themes.clear();

        m_defaultTheme = root.value("defaultTheme", "defaultImage");
        m_defaultViewId = root.value("defaultViewId", 1);

        if (root.contains("views") && root["views"].is_array()) {
            for (const auto& item : root["views"]) {
                ViewConfig v;
                v.viewId = item.value("viewId", 0);
                v.viewName = item.value("viewName", "");
                m_views.push_back(v);
            }
        }

        if (root.contains("themes") && root["themes"].is_array()) {
            for (const auto& item : root["themes"]) {
                ThemeConfig t;
                t.themeId = item.value("themeId", 0);
                t.themeName = item.value("themeName", "");
                t.themeHighlightColor = item.value("themeHighlightColor", "");
                t.themeDisableColor = item.value("themeDisableColor", "");
                t.themeNormalColor = item.value("themeNormalColor", "");
                t.themeActiveColor = item.value("themeActiveColor", "");
                t.fontFamily = item.value("fontFamily", "");
                t.assetsPath = item.value("assetsPath", "");
                t.uiLayoutResourcePath = item.value("uiLayoutResourcePath", "");
                t.isSupported = item.value("isSupported", false);
                if (item.contains("supportedViews") && item["supportedViews"].is_array()) {
                    t.supportedViews = item["supportedViews"].get<std::vector<int32_t>>();
                }
                m_themes.push_back(t);
            }
        }

        if (!setActiveView(m_defaultViewId)) {
            if (!setActiveView("twoDial")) applyFallbackDefaults();
        }

        if (!setActiveTheme(m_defaultTheme)) {
            if (!setActiveTheme("defaultImage")) applyFallbackDefaults();
        }

        return true;
    } catch (...) {
        LOG_INFO("ThemeManager::loadConfig catch error");
        applyFallbackDefaults();
        return false;
    }
}

void ThemeManager::applyTheme(const ThemeConfig& theme) {
    m_activeThemeId = theme.themeId;
    m_activeThemeName = theme.themeName;
    m_themeHighlightColor = theme.themeHighlightColor;
    m_themeDisableColor = theme.themeDisableColor;
    m_themeNormalColor = theme.themeNormalColor;
    m_themeActiveColor = theme.themeActiveColor;
    m_fontFamily = theme.fontFamily;
    m_assetsPath = theme.assetsPath;
    m_uiLayoutResourcePath = theme.uiLayoutResourcePath;
    m_supportedViews = theme.supportedViews;
    m_isSupported = theme.isSupported;
}

void ThemeManager::applyView(const ViewConfig& view) {
    m_activeViewId = view.viewId;
    m_activeViewName = view.viewName;
}

bool ThemeManager::setActiveTheme(const std::string& themeName) {
    auto it = std::find_if(m_themes.begin(), m_themes.end(), [&](const ThemeConfig& t) {
        return t.themeName == themeName && t.isSupported;
    });
    if (it == m_themes.end()) return false;
    applyTheme(*it);
    return true;
}

bool ThemeManager::setActiveTheme(int32_t themeId) {
    auto it = std::find_if(m_themes.begin(), m_themes.end(), [&](const ThemeConfig& t) {
        return t.themeId == themeId && t.isSupported;
    });
    if (it == m_themes.end()) return false;
    applyTheme(*it);
    return true;
}

bool ThemeManager::setActiveView(const std::string& viewName) {
    auto it = std::find_if(m_views.begin(), m_views.end(), [&](const ViewConfig& v) {
        return v.viewName == viewName;
    });
    if (it == m_views.end()) return false;
    applyView(*it);
    return true;
}

bool ThemeManager::setActiveView(int32_t viewId) {
    auto it = std::find_if(m_views.begin(), m_views.end(), [&](const ViewConfig& v) {
        return v.viewId == viewId;
    });
    if (it == m_views.end()) return false;
    applyView(*it);
    return true;
}