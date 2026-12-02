#ifndef TELLTALE_UI_HANDLER_H
#define TELLTALE_UI_HANDLER_H

#pragma once

#include <QByteArray>
#include <QJsonObject>
#include <QObject>
#include <QSet>
#include <QString>
#include <QVariant>
#include <QVariantList>
#include <QVariantMap>
#include <QVector>
#include <cstdint>

struct TelltaleDefinition {
    int id = 0;
    int parentId = 0;
    QString category;
    QString signal;
    int position = 0;
    int priority = 0;
    bool bulbcheck = false;
    bool isChild = false;
    QString source;
    QVariantMap extraFields;
};

struct TelltaleRuntimeState {
    TelltaleDefinition def;
    bool signalActive = false;
    bool bulbcheckActive = false;
    bool dependencyActive = false;
    bool finalActive = false;
    int activationOrder = 0;
};

class TelltaleUiHandler : public QObject {
    Q_OBJECT

    Q_PROPERTY(QString activeConfigSource READ activeConfigSource NOTIFY configSourceChanged)
    Q_PROPERTY(QString activeTheme READ activeTheme NOTIFY themeChanged)
    Q_PROPERTY(bool bulbCheckEnabled READ bulbCheckEnabled WRITE setBulbCheckEnabled NOTIFY bulbCheckEnabledChanged)
    Q_PROPERTY(QVariantList activeTelltales READ activeTelltales NOTIFY telltalesChanged)
    Q_PROPERTY(QVariantMap positionSlots READ positionSlots NOTIFY telltalesChanged)

public:
    explicit TelltaleUiHandler(QObject *parent = nullptr);
    ~TelltaleUiHandler() override = default;

    // Getters
    QString activeConfigSource() const { return m_activeConfigSource; }
    QString activeTheme() const { return m_activeTheme; }
    bool bulbCheckEnabled() const { return m_bulbCheckEnabled; }
    QVariantList activeTelltales() const { return m_activeTelltales; }
    QVariantMap positionSlots() const { return m_positionSlots; }
    QString themeConfigPath() const { return m_themeConfigPath; }
    QString commonTelltalePath() const { return m_commonTelltalePath; }

    // Setters & path configuration
    void setThemeConfigPath(const QString &path);
    void setCommonTelltalePath(const QString &path);
    void setBulbCheckEnabled(bool enabled);

    // Configuration selection & resource callbacks (ResourceHandler loads, TelltaleUiHandler decides)
    Q_INVOKABLE void startConfigSelection();
    Q_INVOKABLE void onThemeChanged(const QString &themeName);
    Q_INVOKABLE void onResourceLoaded(const QString &path, const QByteArray &rawData);
    Q_INVOKABLE void onResourceLoadFailed(const QString &path, const QString &errorString);

    // Database / VehicleDataManager / signal integration
    Q_INVOKABLE void syncFromVehicleDatabase();
    Q_INVOKABLE void onTellTaleCallback(uint64_t tellTaleId, int value);
    Q_INVOKABLE void onSignalUpdated(const QString &signalName, const QVariant &value);
    Q_INVOKABLE void onSignalsBatchUpdated(const QVariantMap &signalsMap);

    // Query helpers
    Q_INVOKABLE bool isTelltaleActive(int telltaleId) const;
    Q_INVOKABLE QVariantMap slotForPosition(int position) const;

signals:
    void requestResourceLoad(const QString &path);
    void configSourceChanged();
    void themeChanged();
    void bulbCheckEnabledChanged();
    void telltalesChanged();
    void validationWarning(const QString &message);

protected:
    // Extension hooks for future modifications by your team/sir
    virtual bool evaluateSignalCondition(const TelltaleDefinition &def, const QVariant &rawValue) const;
    virtual void applyCustomDependencyRules(QVector<TelltaleRuntimeState> &states);
    virtual int comparePriority(const TelltaleRuntimeState &a, const TelltaleRuntimeState &b) const;
    virtual QVariantMap buildTelltalePayload(const TelltaleRuntimeState &state) const;

private:
    enum class ConfigStage {
        Idle,
        AwaitingThemeConfig,
        AwaitingThemeDefinition,
        AwaitingThemeTelltale,
        AwaitingCommonTelltale
    };

    void requestCommonTelltale();
    void applyBuiltInDefaults(const QString &reason);
    bool parseAndValidateTelltaleJson(const QByteArray &rawData,
                                      QVector<TelltaleDefinition> &outDefs,
                                      QString *errorOut) const;
    bool parseTelltaleEntryObject(const QJsonObject &obj,
                                  const QString &category,
                                  int parentId,
                                  const TelltaleDefinition *parentDef,
                                  QVector<TelltaleDefinition> &outDefs,
                                  QString *errorOut) const;

    void rebuildDefinitions(const QVector<TelltaleDefinition> &newDefs, const QString &sourceLabel);
    void propagateParentDependencies(int currentId,
                                     QVector<TelltaleRuntimeState> &states,
                                     QSet<int> &visitedIds) const;
    void evaluateAndPublish();

    ConfigStage m_stage = ConfigStage::Idle;
    QString m_themeConfigPath = QStringLiteral("config/themeConfig.json");
    QString m_commonTelltalePath = QStringLiteral("C:/hmiworkspace/ClusterHMI/ClusterHMI/telltaleUiHandler/Telltale.json");
    QString m_themeDefinitionPath;
    QString m_themeTelltalePath;

    QString m_activeTheme = QStringLiteral("defaultColor");
    QString m_activeConfigSource = QStringLiteral("default");
    bool m_bulbCheckEnabled = false;
    int m_nextActivationOrder = 1;

    QVector<TelltaleDefinition> m_definitions;
    QVariantMap m_signalCache;
    QSet<int> m_activeIds;
    QVariantList m_activeTelltales;
    QVariantMap m_positionSlots;
};

#endif // TELLTALE_UI_HANDLER_H