#include "TelltaleUiHandler.h"
#include "VehicleDatabase.h"
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonParseError>
#include <QMap>
#include <algorithm>

TelltaleUiHandler::TelltaleUiHandler(QObject *parent)
    : QObject(parent) {
    applyBuiltInDefaults(QStringLiteral("Initialized with built-in defaults"));
}

void TelltaleUiHandler::setThemeConfigPath(const QString &path) {
    if (!path.trimmed().isEmpty()) {
        m_themeConfigPath = path.trimmed();
    }
}

void TelltaleUiHandler::setCommonTelltalePath(const QString &path) {
    if (!path.trimmed().isEmpty()) {
        m_commonTelltalePath = path.trimmed();
    }
}

void TelltaleUiHandler::setBulbCheckEnabled(bool enabled) {
    if (m_bulbCheckEnabled == enabled) {
        return;
    }
    m_bulbCheckEnabled = enabled;
    emit bulbCheckEnabledChanged();
    evaluateAndPublish();
}

void TelltaleUiHandler::startConfigSelection() {
    m_themeDefinitionPath.clear();
    m_themeTelltalePath.clear();
    m_stage = ConfigStage::AwaitingThemeConfig;
    emit requestResourceLoad(m_themeConfigPath);
}

void TelltaleUiHandler::onThemeChanged(const QString &themeName) {
    const QString trimmed = themeName.trimmed();
    if (!trimmed.isEmpty() && trimmed != m_activeTheme) {
        m_activeTheme = trimmed;
        emit themeChanged();
    }
    startConfigSelection();
}

void TelltaleUiHandler::requestCommonTelltale() {
    m_stage = ConfigStage::AwaitingCommonTelltale;
    emit requestResourceLoad(m_commonTelltalePath);
}

void TelltaleUiHandler::onResourceLoaded(const QString &path, const QByteArray &rawData) {
    if (m_stage == ConfigStage::AwaitingThemeConfig && path == m_themeConfigPath) {
        QJsonParseError parseErr;
        const QJsonDocument doc = QJsonDocument::fromJson(rawData, &parseErr);
        if (parseErr.error != QJsonParseError::NoError || !doc.isObject()) {
            emit validationWarning(QStringLiteral("Invalid themeConfig.json: %1").arg(parseErr.errorString()));
            requestCommonTelltale();
            return;
        }

        const QJsonObject root = doc.object();
        const QString themeFromCfg = root.value(QStringLiteral("activeTheme")).toString(m_activeTheme).trimmed();
        if (!themeFromCfg.isEmpty() && themeFromCfg != m_activeTheme) {
            m_activeTheme = themeFromCfg;
            emit themeChanged();
        }

        // Resolve theme file path from themeConfig.json
        m_themeDefinitionPath = root.value(QStringLiteral("themeConfigPath")).toString().trimmed();
        if (m_themeDefinitionPath.isEmpty() && root.value(QStringLiteral("themes")).isObject()) {
            const QJsonObject themeObj =
                root.value(QStringLiteral("themes")).toObject().value(m_activeTheme).toObject();
            m_themeDefinitionPath = themeObj.value(QStringLiteral("configPath")).toString().trimmed();
        }

        if (!m_themeDefinitionPath.isEmpty()) {
            m_stage = ConfigStage::AwaitingThemeDefinition;
            emit requestResourceLoad(m_themeDefinitionPath);
        } else {
            requestCommonTelltale();
        }
        return;
    }

    if (m_stage == ConfigStage::AwaitingThemeDefinition && path == m_themeDefinitionPath) {
        QJsonParseError parseErr;
        const QJsonDocument doc = QJsonDocument::fromJson(rawData, &parseErr);
        if (parseErr.error == QJsonParseError::NoError && doc.isObject()) {
            const QJsonObject themeObj = doc.object();
            m_themeTelltalePath = themeObj.value(QStringLiteral("telltaleJsonPath")).toString().trimmed();
            if (m_themeTelltalePath.isEmpty()) {
                m_themeTelltalePath = themeObj.value(QStringLiteral("telltaleConfig")).toString().trimmed();
            }
        }

        // If the theme has its own telltale.json path, request ResourceHandler to load it;
        // otherwise fall back to the common telltale.json.
        if (!m_themeTelltalePath.isEmpty()) {
            m_stage = ConfigStage::AwaitingThemeTelltale;
            emit requestResourceLoad(m_themeTelltalePath);
        } else {
            requestCommonTelltale();
        }
        return;
    }

    if (m_stage == ConfigStage::AwaitingThemeTelltale && path == m_themeTelltalePath) {
        QVector<TelltaleDefinition> parsed;
        QString errorMsg;
        if (parseAndValidateTelltaleJson(rawData, parsed, &errorMsg)) {
            rebuildDefinitions(parsed, QStringLiteral("theme"));
            m_stage = ConfigStage::Idle;
        } else {
            emit validationWarning(QStringLiteral("Theme telltale JSON invalid (%1), falling back to common")
                                       .arg(errorMsg));
            requestCommonTelltale();
        }
        return;
    }
//The common JSON goes through the same parsing and validation process.
    if (m_stage == ConfigStage::AwaitingCommonTelltale && path == m_commonTelltalePath) {
        QVector<TelltaleDefinition> parsed;
        QString errorMsg;
        if (parseAndValidateTelltaleJson(rawData, parsed, &errorMsg)) {
            rebuildDefinitions(parsed, QStringLiteral("common"));
            m_stage = ConfigStage::Idle;
        } else {
            emit validationWarning(QStringLiteral("Common telltale JSON invalid (%1), using built-in defaults")
                                       .arg(errorMsg));
            applyBuiltInDefaults(errorMsg);
        }
    }
}

void TelltaleUiHandler::onResourceLoadFailed(const QString &path, const QString &errorString) {
    emit validationWarning(QStringLiteral("Failed to load '%1': %2").arg(path, errorString));

    if (m_stage == ConfigStage::AwaitingThemeConfig ||
        m_stage == ConfigStage::AwaitingThemeDefinition ||
        m_stage == ConfigStage::AwaitingThemeTelltale) {
        requestCommonTelltale();
    } else if (m_stage == ConfigStage::AwaitingCommonTelltale) {
        applyBuiltInDefaults(errorString);
    }
}

bool TelltaleUiHandler::parseTelltaleEntryObject(const QJsonObject &obj,
                                                 const QString &category,
                                                 int parentId,
                                                 const TelltaleDefinition *parentDef,
                                                 QVector<TelltaleDefinition> &outDefs,
                                                 QString *errorOut) const {
    const int id = obj.value(QStringLiteral("id")).toInt(-1);
    const QString signal = obj.value(QStringLiteral("signal")).toString().trimmed();
    const QString source = obj.value(QStringLiteral("source"))
                               .toString(parentDef ? parentDef->source : QString())
                               .trimmed();

    const int defaultPos = parentDef ? parentDef->position : -1;
    const int defaultPri = parentDef ? parentDef->priority : 0;
    const bool defaultBulb = parentDef ? parentDef->bulbcheck : false;

    const int position = obj.value(QStringLiteral("position")).toInt(defaultPos);
    const int priority = obj.value(QStringLiteral("priority")).toInt(defaultPri);
    const bool bulbcheck = obj.value(QStringLiteral("bulbcheck")).toBool(defaultBulb);

    if (id <= 0 || signal.isEmpty() || position <= 0 || source.isEmpty()) {
        if (errorOut) {
            *errorOut = QStringLiteral("Invalid telltale entry (id=%1, signal='%2', pos=%3)")
            .arg(id)
                .arg(signal)
                .arg(position);
        }
        return false;
    }
    //This creates a C++ runtime object from the JSON entry.
    TelltaleDefinition def;
    def.id = id;
    def.parentId = parentId;
    def.category = category;
    def.signal = signal;
    def.position = position;
    def.priority = priority;
    def.bulbcheck = bulbcheck;
    def.isChild = (parentId > 0);
    def.source = source;

    // Preserve any additional fields for future enhancements
    QVariantMap extras;
    for (auto it = obj.begin(); it != obj.end(); ++it) {
        const QString &key = it.key();
        if (key != QLatin1String("id") &&
            key != QLatin1String("signal") &&
            key != QLatin1String("position") &&
            key != QLatin1String("priority") &&
            key != QLatin1String("bulbcheck") &&
            key != QLatin1String("source") &&
            key != QLatin1String("signals")) {
            extras.insert(key, it.value().toVariant());
        }
    }
    def.extraFields = extras;

    outDefs.append(def);

    // Parse nested child items under "signals" (e.g. door_status id 8 -> 81..86, seatBelt id 9 -> 91..94)
    if (obj.contains(QStringLiteral("signals")) && obj.value(QStringLiteral("signals")).isArray()) {
        const QJsonArray childArr = obj.value(QStringLiteral("signals")).toArray();
        for (const QJsonValue &childVal : childArr) {
            if (!childVal.isObject()) {
                continue;
            }
            if (!parseTelltaleEntryObject(childVal.toObject(), category, id, &def, outDefs, errorOut)) {
                return false;
            }
        }
    }

    return true;
}

bool TelltaleUiHandler::parseAndValidateTelltaleJson(const QByteArray &rawData,
                                                     QVector<TelltaleDefinition> &outDefs,
                                                     QString *errorOut) const {
    if (rawData.isEmpty()) {
        if (errorOut) *errorOut = QStringLiteral("JSON data is empty");
        return false;
    }

    QJsonParseError err;
    const QJsonDocument doc = QJsonDocument::fromJson(rawData, &err);
    if (err.error != QJsonParseError::NoError || !doc.isObject()) {
        if (errorOut) *errorOut = err.errorString();
        return false;
    }

    const QJsonObject root = doc.object();
    const QJsonValue featuresVal = root.value(QStringLiteral("features"));
    if (!featuresVal.isObject()) {
        if (errorOut) *errorOut = QStringLiteral("Missing 'features' object");
        return false;
    }

    QVector<TelltaleDefinition> collected;
    const QJsonObject featuresObj = featuresVal.toObject();
    for (auto catIt = featuresObj.begin(); catIt != featuresObj.end(); ++catIt) {
        if (!catIt.value().isArray()) {
            continue;
        }
        const QJsonArray itemsArr = catIt.value().toArray();
        for (const QJsonValue &itemVal : itemsArr) {
            if (!itemVal.isObject()) {
                continue;
            }
            if (!parseTelltaleEntryObject(itemVal.toObject(),
                                          catIt.key(),
                                          0,
                                          nullptr,
                                          collected,
                                          errorOut)) {
                return false;
            }
        }
    }

    if (collected.isEmpty()) {
        if (errorOut) *errorOut = QStringLiteral("No telltale entries found in 'features'");
        return false;
    }

    outDefs = collected;
    return true;
}

void TelltaleUiHandler::applyBuiltInDefaults(const QString &reason) {
    Q_UNUSED(reason);
    QVector<TelltaleDefinition> defaults;

    TelltaleDefinition doorMain{
        8, 0, QStringLiteral("door_status"), QStringLiteral("doorOpenWarning"),
        8, 100, false, false, QStringLiteral("qrc:/assets/common/telltaleImages/door_open.png"), {}
    };
    defaults.append(doorMain);

    defaults.append({
        82, 8, QStringLiteral("door_status"), QStringLiteral("doorFROpenWarning"),
        8, 100, false, true, QStringLiteral("qrc:/assets/common/telltaleImages/front_right_door_open.png"), {}
    });

    defaults.append({
        9, 0, QStringLiteral("safety"), QStringLiteral("seatBeltWarning"),
        9, 100, true, false, QStringLiteral("qrc:/assets/common/telltaleImages/seat_belt_warning.png"), {}
    });

    rebuildDefinitions(defaults, QStringLiteral("default"));
    m_stage = ConfigStage::Idle;
}

void TelltaleUiHandler::rebuildDefinitions(const QVector<TelltaleDefinition> &newDefs,
                                           const QString &sourceLabel) {
    m_definitions = newDefs;
    if (m_activeConfigSource != sourceLabel) {
        m_activeConfigSource = sourceLabel;
        emit configSourceChanged();
    }
    evaluateAndPublish();
}

// Reads current telltale state from VehicleDatabase::instance().tellTaleData()
void TelltaleUiHandler::syncFromVehicleDatabase() {
    const VehicleTellTaleData &tt = VehicleDatabase::instance().tellTaleData();

    m_signalCache.insert(QStringLiteral("seatBeltWarning"), tt.seatBeltWarning != 0);
    m_signalCache.insert(QStringLiteral("batteryWarning"), tt.batteryWarning != 0);
    m_signalCache.insert(QStringLiteral("engineWarning"), tt.engineWarning != 0);
    m_signalCache.insert(QStringLiteral("doorOpenWarning"), tt.doorOpenWarning != 0);
    m_signalCache.insert(QStringLiteral("doorFROpenWarning"), tt.doorFROpenWarning != 0);
    m_signalCache.insert(QStringLiteral("doorFLOpenWarning"), tt.doorFLOpenWarning != 0);
    m_signalCache.insert(QStringLiteral("doorRLOpenWarning"), tt.doorRLOpenWarning != 0);
    m_signalCache.insert(QStringLiteral("doorRROpenWarning"), tt.doorRROpenWarning != 0);
    m_signalCache.insert(QStringLiteral("doorTGOpenWarning"), tt.doorTGOpenWarning != 0);
    m_signalCache.insert(QStringLiteral("doorHoodOpenWarning"), tt.doorHoodOpenWarning != 0);

    evaluateAndPublish();
}

// Handles single telltale callback (e.g. from VehicleDataManager::vehicleTellTaleDataCbk)
void TelltaleUiHandler::onTellTaleCallback(uint64_t tellTaleId, int value) {
    for (const TelltaleDefinition &def : m_definitions) {
        if (static_cast<uint64_t>(def.id) == tellTaleId) {
            onSignalUpdated(def.signal, value);
            return;
        }
    }
}

void TelltaleUiHandler::onSignalUpdated(const QString &signalName, const QVariant &value) {
    if (signalName.isEmpty()) {
        return;
    }
    if (m_signalCache.value(signalName) == value) {
        return;
    }
    m_signalCache.insert(signalName, value);
    evaluateAndPublish();
}

void TelltaleUiHandler::onSignalsBatchUpdated(const QVariantMap &signalsMap) {
    for (auto it = signalsMap.begin(); it != signalsMap.end(); ++it) {
        if (!it.key().isEmpty()) {
            m_signalCache.insert(it.key(), it.value());
        }
    }
    evaluateAndPublish();
}

bool TelltaleUiHandler::evaluateSignalCondition(const TelltaleDefinition &def,
                                                const QVariant &rawValue) const {
    Q_UNUSED(def);
    if (!rawValue.isValid() || rawValue.isNull()) {
        return false;
    }
    if (rawValue.typeId() == QMetaType::Bool) {
        return rawValue.toBool();
    }
    bool ok = false;
    const int intVal = rawValue.toInt(&ok);
    if (ok) {
        return intVal != 0;
    }
    return rawValue.toBool();
}

void TelltaleUiHandler::propagateParentDependencies(int currentId,
                                                    QVector<TelltaleRuntimeState> &states,
                                                    QSet<int> &visitedIds) const {
    if (visitedIds.contains(currentId)) {
        return; // Guard against cycles
    }
    visitedIds.insert(currentId);

    int parentId = 0;
    for (const TelltaleRuntimeState &st : states) {
        if (st.def.id == currentId) {
            parentId = st.def.parentId;
            break;
        }
    }

    if (parentId > 0) {
        for (TelltaleRuntimeState &parentState : states) {
            if (parentState.def.id == parentId) {
                parentState.dependencyActive = true;
                propagateParentDependencies(parentId, states, visitedIds);
                break;
            }
        }
    }
}

// void TelltaleUiHandler::applyCustomDependencyRules(QVector<TelltaleRuntimeState> &states) {
//     for (const TelltaleRuntimeState &st : states) {
//         if (st.signalActive || st.bulbcheckActive) {
//             if (st.def.parentId > 0) {
//                 QSet<int> visited;
//                 visited.insert(st.def.id);
//                 propagateParentDependencies(st.def.parentId, states, visited);
//                 for (TelltaleRuntimeState &parentState : states) {
//                     if (parentState.def.id == st.def.parentId) {
//                         parentState.dependencyActive = true;
//                     }
//                 }
//             }
//         }
//     }
// }
void TelltaleUiHandler::applyCustomDependencyRules(
    QVector<TelltaleRuntimeState> &states)
{
    // First, reset dependency and final state.
    for (auto &state : states)
    {
        state.dependencyActive = false;
        state.finalActive = false;
    }

    // Evaluate parent-child dependency.
    for (auto &childState : states)
    {
        if (!childState.def.isChild ||
            childState.def.parentId <= 0)
        {
            continue;
        }

        // Find the actual parent definition.
        auto parentIt = std::find_if(
            states.begin(),
            states.end(),
            [&childState](const TelltaleRuntimeState &state)
            {
                return state.def.id == childState.def.parentId;
            });

        // Parent does not exist.
        if (parentIt == states.end())
        {
            childState.finalActive = false;
            continue;
        }

        // Parent's actual vehicle signal must be active.
        if (!parentIt->signalActive)
        {
            childState.finalActive = false;
            continue;
        }

        // Parent is active.
        // Now the child is allowed to be evaluated.
        childState.dependencyActive = true;

        childState.finalActive =
            childState.signalActive ||
            childState.bulbcheckActive;
    }

    // Evaluate independent / parent Telltales.
    for (auto &state : states)
    {
        if (state.def.isChild)
        {
            continue;
        }

        state.finalActive =
            state.signalActive ||
            state.bulbcheckActive;
    }
}

int TelltaleUiHandler::comparePriority(const TelltaleRuntimeState &a,
                                       const TelltaleRuntimeState &b) const {
    // Higher priority value wins first (e.g., 100 > 90 > 80 > 60 > 50)
    if (a.def.priority != b.def.priority) {
        return (a.def.priority > b.def.priority) ? -1 : 1;
    }
    // Prefer specific child indicator over generic parent when priority matches
    if (a.def.isChild != b.def.isChild) {
        return a.def.isChild ? -1 : 1;
    }
    if (a.activationOrder != b.activationOrder) {
        return (a.activationOrder < b.activationOrder) ? -1 : 1;
    }
    return (a.def.id < b.def.id) ? -1 : (a.def.id > b.def.id ? 1 : 0);
}
//This function converts a C++ runtime state into a QVariantMap
QVariantMap TelltaleUiHandler::buildTelltalePayload(const TelltaleRuntimeState &state) const {
    return {
        {QStringLiteral("id"), state.def.id},
        {QStringLiteral("parentId"), state.def.parentId},
        {QStringLiteral("category"), state.def.category},
        {QStringLiteral("signal"), state.def.signal},
        {QStringLiteral("position"), state.def.position},
        {QStringLiteral("priority"), state.def.priority},
        {QStringLiteral("bulbcheck"), state.def.bulbcheck},
        {QStringLiteral("isChild"), state.def.isChild},
        {QStringLiteral("source"), state.def.source},
        {QStringLiteral("extra"), state.def.extraFields}
    };
}

void TelltaleUiHandler::evaluateAndPublish() {
    QVector<TelltaleRuntimeState> states;
    states.reserve(m_definitions.size());

    for (const TelltaleDefinition &def : m_definitions) {
        TelltaleRuntimeState st;
        st.def = def;
        st.signalActive = evaluateSignalCondition(def, m_signalCache.value(def.signal));
        st.bulbcheckActive = m_bulbCheckEnabled && def.bulbcheck;
        st.dependencyActive = false;
        st.finalActive = false;
        states.append(st);
    }

    applyCustomDependencyRules(states);

    QSet<int> newActiveIds;
    QMap<int, QVector<TelltaleRuntimeState>> groupedByPosition;
    QVariantList flatActiveList;

    for (TelltaleRuntimeState &st : states) {
       // st.finalActive = st.signalActive || st.bulbcheckActive || st.dependencyActive;
        if (!st.finalActive) {
            continue;
        }

        // if (!m_activeIds.contains(st.def.id)) {
        //     st.activationOrder = m_nextActivationOrder++;
        // } else {
        //     st.activationOrder = m_nextActivationOrder;
        // }

        newActiveIds.insert(st.def.id);
        flatActiveList.append(buildTelltalePayload(st));
        groupedByPosition[st.def.position].append(st);
    }

    QVariantMap slotMap;
    for (auto it = groupedByPosition.begin(); it != groupedByPosition.end(); ++it) {
        QVector<TelltaleRuntimeState> &bucket = it.value();
        std::sort(bucket.begin(), bucket.end(),
                  [this](const TelltaleRuntimeState &lhs, const TelltaleRuntimeState &rhs) {
                      return comparePriority(lhs, rhs) < 0;
                  });

        QVariantList rankedPayloads;
        rankedPayloads.reserve(bucket.size());
        for (const TelltaleRuntimeState &item : bucket) {
            rankedPayloads.append(buildTelltalePayload(item));
        }

        const int overflowCount = qMax(0, static_cast<int>(bucket.size()) - 1);
        slotMap.insert(QString::number(it.key()), QVariantMap{
                                                      {QStringLiteral("position"), it.key()},
                                                      {QStringLiteral("primary"), buildTelltalePayload(bucket.first())},
                                                      {QStringLiteral("items"), rankedPayloads},
                                                      {QStringLiteral("overflowCount"), overflowCount}
                                                  });
    }

    m_activeIds = newActiveIds;
    m_activeTelltales = flatActiveList;
    m_positionSlots = slotMap;
    emit telltalesChanged();
}

bool TelltaleUiHandler::isTelltaleActive(int telltaleId) const {
    return m_activeIds.contains(telltaleId);
}

QVariantMap TelltaleUiHandler::slotForPosition(int position) const {
    return m_positionSlots.value(QString::number(position)).toMap();
}