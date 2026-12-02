#include "ResourceHandler.h"
#include <QResource>
#include <QFile>
#include <QJsonDocument>
#include <QDebug>
#include "ResourceController.h"
#include <QCoreApplication>
#include <QString>
#include <QThread>
#include <QDebug>
#include "ThemeManager.h"

ResourceHandler::ResourceHandler(QObject* parent)
    : QObject(parent)
{
    m_iRCCRequestCount = 0;
    m_iRCCRequestSucessCount = 0;
    m_iJsonRequestSucessCount = 0;

    const std::string baseDir = QCoreApplication::applicationDirPath().toStdString();
    qDebug() << "[ResourceHandler] ResourceHandler"
             << "Thread ID:" << QThread::currentThreadId() << "baseDir=" << baseDir ;
    ResourceController::instance().setHandler(this);
    const std::string themePath = baseDir + "/themeConfig.json";
    m_iJsonRequestCount = 1;
    ResourceController::instance().loadJSON(themePath,0);
}

ResourceHandler::~ResourceHandler()
{
    ResourceController::instance().setHandler(nullptr);
}

bool ResourceHandler::loadRccFile(const std::string& filePath, int32_t id)
{
    qDebug() << "[ResourceHandler] loadRccFile | ID:" << id
             << "| Thread ID:" << QThread::currentThreadId()
             << "| File:" << QString::fromStdString(filePath);

    const QString qPath = QString::fromStdString(filePath);
    const bool success = QResource::registerResource(qPath);
    m_iRCCRequestSucessCount += 1;

    if (!success) {
        qWarning() << "ResourceHandler: Failed to register RCC" << id << qPath;
    }
    if(m_iRCCRequestCount == m_iRCCRequestSucessCount) {
        m_iRCCRequestCount = 0;
        m_iRCCRequestSucessCount = 0;
        emit rccLoaded(id, success);
    }
    return success;
}

bool ResourceHandler::loadLuaFile(const std::string& filePath, int32_t id)
{
    Q_UNUSED(filePath);
    Q_UNUSED(id);
    // Not used in Qt HMI
    return false;
}

bool ResourceHandler::loadUnityFile(const std::string& filePath, int32_t id)
{
    Q_UNUSED(filePath);
    Q_UNUSED(id);
    // Not used in Qt HMI
    return false;
}

bool ResourceHandler::loadJsonFile(const std::string& filePath, int32_t id)
{
    qDebug() << "[ResourceHandler] loadJsonFile | ID:" << id
             << "| Thread ID:" << QThread::currentThreadId()
             << "| File:" << QString::fromStdString(filePath);

    if(id == 0)
    {
        const bool themeLoad = ThemeManager::getInstance().loadConfig(filePath);

        if (!themeLoad) {
            qWarning() << "ResourceHandler: JSON parse error to load theme";
        }
        emit themeJsonLoaded(id, themeLoad);
        return themeLoad;
    }

    const QString qPath = QString::fromStdString(filePath);
    QFile file(qPath);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "ResourceHandler: Failed to open JSON" << id << qPath;
        emit jsonLoaded(id, false);
        return false;
    }

    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &parseError);
    const bool success = (parseError.error == QJsonParseError::NoError && !doc.isNull());

    if (!success) {
        qWarning() << "ResourceHandler: JSON parse error" << id << parseError.errorString();
    }

    // Store or pass parsed QJsonDocument/QJsonObject to your config manager here if needed

    emit jsonLoaded(id, success);
    return success;
}

// --- Read-only Getters ---

int ResourceHandler::activeThemeId() const
{
    return static_cast<int>(ThemeManager::getInstance().getActiveThemeId());
}

QString ResourceHandler::activeThemeName() const
{
    return QString::fromStdString(ThemeManager::getInstance().getActiveThemeName());
}

QString ResourceHandler::themeHighlightColor() const
{
    return QString::fromStdString(ThemeManager::getInstance().getThemeHighlightColor());
}

QString ResourceHandler::themeDisableColor() const
{
    return QString::fromStdString(ThemeManager::getInstance().getThemeDisableColor());
}

QString ResourceHandler::themeNormalColor() const
{
    return QString::fromStdString(ThemeManager::getInstance().getThemeNormalColor());
}

QString ResourceHandler::themeActiveColor() const
{
    return QString::fromStdString(ThemeManager::getInstance().getThemeActiveColor());
}

QString ResourceHandler::fontFamily() const
{
    return QString::fromStdString(ThemeManager::getInstance().getFontFamily());
}

QString ResourceHandler::assetsPath() const
{
    return QString::fromStdString(ThemeManager::getInstance().getAssetsPath());
}

QString ResourceHandler::uiLayoutResourcePath() const
{
    return QString::fromStdString(ThemeManager::getInstance().getUiLayoutResourcePath());
}

QUrl ResourceHandler::qurlPath() const
{
    const QUrl url(QStringLiteral("qrc:/uiPresenters"));
    return url;
}

QUrl ResourceHandler::themeUrl() const
{
    const QUrl url("qrc:/uiPresenters/"+ QString::fromStdString(ThemeManager::getInstance().getActiveThemeName()));
    return url;
}

QUrl ResourceHandler::commonUrl() const
{
    const QUrl url(QStringLiteral("qrc:/uiPresenters/commonComponents"));
    return url;
}

void ResourceHandler::loadThemeResource(int id, bool success)
{
    qDebug() << "[ResourceHandler] loadThemeResource | ID:" << id
             << "| success " << success;
    if (success) {
        m_iRCCRequestSucessCount = 0;
        m_iRCCRequestCount = 5;
        const std::string baseDir = QCoreApplication::applicationDirPath().toStdString();
        ResourceController::instance().loadRCC(baseDir+"/"+ThemeManager::getInstance().getActiveThemeName()+".rcc",
                                               ThemeManager::getInstance().getActiveThemeId());
        ResourceController::instance().loadRCC(baseDir+"/"+ThemeManager::getInstance().getActiveThemeName()+"Resources.rcc",
                                               ThemeManager::getInstance().getActiveThemeId());
        ResourceController::instance().loadRCC(baseDir+"/commonComponents.rcc",
                                               ThemeManager::getInstance().getActiveThemeId());
        ResourceController::instance().loadRCC(baseDir + "/commonResources.rcc", ThemeManager::getInstance().getActiveThemeId());
        ResourceController::instance().loadRCC(baseDir+"/common.rcc",              // new
                                               ThemeManager::getInstance().getActiveThemeId());
    }
}

// --- Emit All Property Change Signals ---

void ResourceHandler::notifyAllThemePropertiesChanged()
{
    emit activeThemeIdChanged();
    emit activeThemeNameChanged();
    emit themeHighlightColorChanged();
    emit themeDisableColorChanged();
    emit themeNormalColorChanged();
    emit themeActiveColorChanged();
    emit fontFamilyChanged();
    emit assetsPathChanged();
    emit uiLayoutResourcePathChanged();
}