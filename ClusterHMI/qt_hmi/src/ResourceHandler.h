#ifndef RESOURCE_HANDLER_H
#define RESOURCE_HANDLER_H

#include <QUrl>
#include <QObject>
#include <string>
#include <cstdint>
#include "IResourceHandler.h"

class ResourceHandler : public QObject, public IResourceHandler
{
    Q_OBJECT
    Q_PROPERTY(int activeThemeId READ activeThemeId NOTIFY activeThemeIdChanged)
    Q_PROPERTY(QString activeThemeName READ activeThemeName NOTIFY activeThemeNameChanged)
    Q_PROPERTY(QString themeHighlightColor READ themeHighlightColor NOTIFY themeHighlightColorChanged)
    Q_PROPERTY(QString themeDisableColor READ themeDisableColor NOTIFY themeDisableColorChanged)
    Q_PROPERTY(QString themeNormalColor READ themeNormalColor NOTIFY themeNormalColorChanged)
    Q_PROPERTY(QString themeActiveColor READ themeActiveColor NOTIFY themeActiveColorChanged)
    Q_PROPERTY(QString fontFamily READ fontFamily NOTIFY fontFamilyChanged)
    Q_PROPERTY(QString assetsPath READ assetsPath NOTIFY assetsPathChanged)
    Q_PROPERTY(QString uiLayoutResourcePath READ uiLayoutResourcePath NOTIFY uiLayoutResourcePathChanged)
    Q_PROPERTY(QUrl qurlPath   READ qurlPath)
    Q_PROPERTY(QUrl themeUrl   READ themeUrl)
    Q_PROPERTY(QUrl commonUrl  READ commonUrl CONSTANT)

public:
    explicit ResourceHandler(QObject* parent = nullptr);
    ~ResourceHandler() override;

    // Executed on "resourceLoader" thread (protected by ResourceController mutex)
    bool loadRccFile(const std::string& filePath, int32_t id) override;
    bool loadLuaFile(const std::string& filePath, int32_t id) override;
    bool loadUnityFile(const std::string& filePath, int32_t id) override;

    // Executed on "configControler" thread (protected by ResourceController mutex)
    bool loadJsonFile(const std::string& filePath, int32_t id) override;

    // Read-only Q_PROPERTY getters delegating to ThemeManager
    int activeThemeId() const;
    QString activeThemeName() const;
    QString themeHighlightColor() const;
    QString themeDisableColor() const;
    QString themeNormalColor() const;
    QString themeActiveColor() const;
    QString fontFamily() const;
    QString assetsPath() const;
    QString uiLayoutResourcePath() const;

    QUrl qurlPath () const;
    QUrl themeUrl () const;
    QUrl commonUrl () const;

public slots:
    void loadThemeResource(int id, bool success);

signals:
    void rccLoaded(int id, bool success);
    void jsonLoaded(int id, bool success);
    void themeJsonLoaded(int id, bool success);
    // Property change signals
    void activeThemeIdChanged();
    void activeThemeNameChanged();
    void themeHighlightColorChanged();
    void themeDisableColorChanged();
    void themeNormalColorChanged();
    void themeActiveColorChanged();
    void fontFamilyChanged();
    void assetsPathChanged();
    void uiLayoutResourcePathChanged();

private:
    int32_t m_iRCCRequestCount;
    int32_t m_iJsonRequestCount;
    int32_t m_iRCCRequestSucessCount;
    int32_t m_iJsonRequestSucessCount;
    QUrl m_qurl;
private:
    void notifyAllThemePropertiesChanged();
};

#endif // RESOURCE_HANDLER_H