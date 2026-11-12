#pragma once

#include <string>
#include <vector>
#include <cstdint>

#if defined(OS_WINDOWS) && defined(THEME_MANAGER_BUILD_SHARED)
#if defined(THEME_MANAGER_EXPORTS)
#define THEME_API __declspec(dllexport)
#else
#define THEME_API __declspec(dllimport)
#endif
#else
#define THEME_API
#endif

struct ViewConfig {
    int32_t viewId{0};
    std::string viewName;
};

struct ThemeConfig {
    int32_t themeId{0};
    std::string themeName;
    std::string themeHighlightColor;
    std::string themeDisableColor;
    std::string themeNormalColor;
    std::string themeActiveColor;
    std::string fontFamily;
    std::string assetsPath;
    std::string uiLayoutResourcePath;
    std::vector<int32_t> supportedViews;
    bool isSupported{false};
};

class THEME_API ThemeManager {
public:
    static ThemeManager& getInstance();

    ThemeManager(const ThemeManager&) = delete;
    ThemeManager& operator=(const ThemeManager&) = delete;
    ThemeManager(ThemeManager&&) = delete;
    ThemeManager& operator=(ThemeManager&&) = delete;

    void setConfigPath(const std::string& path);
    bool loadConfig(const std::string& path = "");

    bool setActiveTheme(const std::string& themeName);
    bool setActiveTheme(int32_t themeId);
    bool setActiveView(const std::string& viewName);
    bool setActiveView(int32_t viewId);

    // Getters for Root Properties
    std::string getDefaultTheme() const { return m_defaultTheme; }
    int32_t getDefaultViewId() const { return m_defaultViewId; }
    std::string getConfigPath() const { return m_configPath; }

    // Getters for Active Selection
    std::string getActiveThemeName() const { return m_activeThemeName; }
    int32_t getActiveThemeId() const { return m_activeThemeId; }
    std::string getActiveViewName() const { return m_activeViewName; }
    int32_t getActiveViewId() const { return m_activeViewId; }

    // Getters for Active Theme Properties
    std::string getThemeHighlightColor() const { return m_themeHighlightColor; }
    std::string getThemeDisableColor() const { return m_themeDisableColor; }
    std::string getThemeNormalColor() const { return m_themeNormalColor; }
    std::string getThemeActiveColor() const { return m_themeActiveColor; }
    std::string getFontFamily() const { return m_fontFamily; }
    std::string getAssetsPath() const { return m_assetsPath; }
    std::string getUiLayoutResourcePath() const { return m_uiLayoutResourcePath; }
    std::vector<int32_t> getSupportedViews() const { return m_supportedViews; }
    bool isThemeSupported() const { return m_isSupported; }

    // Collections
    const std::vector<ViewConfig>& getViews() const { return m_views; }
    const std::vector<ThemeConfig>& getThemes() const { return m_themes; }

private:
    ThemeManager();
    ~ThemeManager() = default;

    std::string getExecutableDir() const;
    void applyTheme(const ThemeConfig& theme);
    void applyView(const ViewConfig& view);
    void applyFallbackDefaults();

    std::string m_configPath;
    std::string m_defaultTheme;
    int32_t m_defaultViewId{1};

    // Active View Properties
    int32_t m_activeViewId{1};
    std::string m_activeViewName{"twoDial"};

    // Active Theme Properties
    int32_t m_activeThemeId{3};
    std::string m_activeThemeName{"defaultImage"};
    std::string m_themeHighlightColor{"#00AEEF"};
    std::string m_themeDisableColor{"#404040"};
    std::string m_themeNormalColor{"#FFFFFF"};
    std::string m_themeActiveColor{"#00FF00"};
    std::string m_fontFamily{"arial"};
    std::string m_assetsPath{"defaultImage"};
    std::string m_uiLayoutResourcePath{"classic"};
    std::vector<int32_t> m_supportedViews{1, 2, 3};
    bool m_isSupported{true};

    std::vector<ViewConfig> m_views;
    std::vector<ThemeConfig> m_themes;
};