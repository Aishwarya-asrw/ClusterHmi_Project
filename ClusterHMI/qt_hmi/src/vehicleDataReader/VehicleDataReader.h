#pragma once
#include <QObject>
#include <QTimer>
#include <cstdint>
#include "VehicleDatabase.h"
#include "VehicleDataTypes.h"

class VehicleDataReader : public QObject
{
    Q_OBJECT

    Q_PROPERTY(uint32_t velspeed READ velspeed NOTIFY sigSpeedChanged)
    Q_PROPERTY(uint32_t rpm READ rpm NOTIFY sigRpmChanged)

    Q_PROPERTY(int16_t seatBeltWarning READ seatBeltWarning NOTIFY sigSeatBeltTellTaleDataChanged)
    Q_PROPERTY(int16_t batteryWarning READ batteryWarning NOTIFY sigBatteryTellTaleDataChanged)
    Q_PROPERTY(int16_t engineWarning READ engineWarning NOTIFY sigEngineTellTaleDataChanged)
    Q_PROPERTY(int16_t doorOpenWarning READ doorOpenWarning NOTIFY sigDoorTellTaleDataChanged)
    Q_PROPERTY(int16_t doorFROpenWarning READ doorFROpenWarning NOTIFY sigDoorFRTellTaleDataChanged)
    Q_PROPERTY(int16_t doorFLOpenWarning READ doorFLOpenWarning NOTIFY sigDoorFLTellTaleDataChanged)
    Q_PROPERTY(int16_t doorRLOpenWarning READ doorRLOpenWarning NOTIFY sigDoorRLTellTaleDataChanged)
    Q_PROPERTY(int16_t doorRROpenWarning READ doorRROpenWarning NOTIFY sigDoorRRTellTaleDataChanged)
    Q_PROPERTY(int16_t doorTGOpenWarning READ doorTGOpenWarning NOTIFY sigDoorTGTellTaleDataChanged)
    Q_PROPERTY(int16_t doorHoodOpenWarning READ doorHoodOpenWarning NOTIFY sigDoorHoodTellTaleDataChanged)

public:
    explicit VehicleDataReader(QObject *parent = nullptr);
    ~VehicleDataReader() override = default;

    // Getters for QML properties
    uint32_t velspeed() const;
    uint32_t rpm() const;
    int16_t seatBeltWarning() const;
    int16_t batteryWarning() const;
    int16_t engineWarning() const;
    int16_t doorOpenWarning() const;
    int16_t doorFROpenWarning() const;
    int16_t doorFLOpenWarning() const;
    int16_t doorRLOpenWarning() const;
    int16_t doorRROpenWarning() const;
    int16_t doorTGOpenWarning() const;
    int16_t doorHoodOpenWarning() const;

signals:
    void sigSpeedChanged(uint32_t newSpeed);
    void sigRpmChanged(uint32_t newRpm);
    void sigSeatBeltTellTaleDataChanged();
    void sigBatteryTellTaleDataChanged();
    void sigEngineTellTaleDataChanged();
    void sigDoorTellTaleDataChanged();
    void sigDoorFRTellTaleDataChanged();
    void sigDoorFLTellTaleDataChanged();
    void sigDoorRLTellTaleDataChanged();
    void sigDoorRRTellTaleDataChanged();
    void sigDoorTGTellTaleDataChanged();
    void sigDoorHoodTellTaleDataChanged();

private slots:
    void checkForChanges();

private:
    QTimer *m_pollTimer;

    // Cached values to detect changes
    uint32_t m_velspeed{0};
    uint32_t m_rpm{0};
    VehicleTellTaleData m_tellTaleData{};
};








