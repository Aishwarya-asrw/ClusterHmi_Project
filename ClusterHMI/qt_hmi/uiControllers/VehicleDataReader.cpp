#include "VehicleDataReader.h"
#include <QDebug>

VehicleDataReader::VehicleDataReader(QObject *parent)
    : QObject(parent)
{
    // Setup a timer to poll the database every --ms
    m_pollTimer = new QTimer(this);
    connect(m_pollTimer, &QTimer::timeout, this, &VehicleDataReader::checkForChanges);
    m_pollTimer->start(16);
}

uint32_t VehicleDataReader::velspeed() const
{
    return m_velspeed;
}
uint32_t VehicleDataReader::rpm() const
{
    return m_rpm;
}
int16_t VehicleDataReader::seatBeltWarning() const
{
    return m_tellTaleData.seatBeltWarning;
}

int16_t VehicleDataReader::batteryWarning() const
{
    return m_tellTaleData.batteryWarning;
}

int16_t VehicleDataReader::engineWarning() const
{
    return m_tellTaleData.engineWarning;
}

int16_t VehicleDataReader::doorOpenWarning() const
{
    return m_tellTaleData.doorOpenWarning;
}
// Getters implementation
int16_t VehicleDataReader::doorFROpenWarning() const
{
    return m_tellTaleData.doorFROpenWarning;
}

int16_t VehicleDataReader::doorFLOpenWarning() const
{
    return m_tellTaleData.doorFLOpenWarning;
}

int16_t VehicleDataReader::doorRLOpenWarning() const
{
    return m_tellTaleData.doorRLOpenWarning;
}
int16_t VehicleDataReader::doorRROpenWarning() const
{
    return m_tellTaleData.doorRROpenWarning;
}
int16_t VehicleDataReader::doorTGOpenWarning() const
{
    return m_tellTaleData.doorTGOpenWarning;
}
int16_t VehicleDataReader::doorHoodOpenWarning() const
{
    return m_tellTaleData.doorHoodOpenWarning;
}

void VehicleDataReader::checkForChanges()
{

    // 1. Fetch latest gauge data from the VehicleDatabase singleton
      VehicleGaugeData gaugeData = VehicleDatabase::instance().gaugeData();

    // Check if speed changed
    if (m_velspeed != gaugeData.speed) {
        m_velspeed = gaugeData.speed;
        emit sigSpeedChanged(m_velspeed);
    }
    if (m_rpm != gaugeData.rpm) {
        m_rpm = gaugeData.rpm;
        emit sigRpmChanged(m_rpm);
    }
    // 2. Fetch latest telltale data from the VehicleDatabase singleton
    VehicleTellTaleData tellTaleData = VehicleDatabase::instance().tellTaleData();

    if (m_tellTaleData.seatBeltWarning != tellTaleData.seatBeltWarning) {
        m_tellTaleData.seatBeltWarning = tellTaleData.seatBeltWarning;
        emit sigSeatBeltTellTaleDataChanged();
    }

    if (m_tellTaleData.batteryWarning != tellTaleData.batteryWarning) {
        m_tellTaleData.batteryWarning = tellTaleData.batteryWarning;
        emit sigBatteryTellTaleDataChanged();
    }

    if (m_tellTaleData.engineWarning != tellTaleData.engineWarning) {
        m_tellTaleData.engineWarning = tellTaleData.engineWarning;
        emit sigEngineTellTaleDataChanged();
    }

    if (m_tellTaleData.doorOpenWarning != tellTaleData.doorOpenWarning) {
        m_tellTaleData.doorOpenWarning = tellTaleData.doorOpenWarning;
        emit sigDoorTellTaleDataChanged();
    }

    if (m_tellTaleData.doorFROpenWarning != tellTaleData.doorFROpenWarning) {
        m_tellTaleData.doorFROpenWarning = tellTaleData.doorFROpenWarning;
        emit sigDoorFRTellTaleDataChanged();
    }

    if (m_tellTaleData.doorFLOpenWarning != tellTaleData.doorFLOpenWarning) {
        m_tellTaleData.doorFLOpenWarning = tellTaleData.doorFLOpenWarning;
        emit sigDoorFLTellTaleDataChanged();
    }

    if (m_tellTaleData.doorRLOpenWarning != tellTaleData.doorRLOpenWarning) {
        m_tellTaleData.doorRLOpenWarning = tellTaleData.doorRLOpenWarning;
        emit sigDoorRLTellTaleDataChanged();
    }

    if (m_tellTaleData.doorRROpenWarning != tellTaleData.doorRROpenWarning) {
        m_tellTaleData.doorRROpenWarning = tellTaleData.doorRROpenWarning;
        emit sigDoorRRTellTaleDataChanged();
    }

    if (m_tellTaleData.doorTGOpenWarning != tellTaleData.doorTGOpenWarning) {
        m_tellTaleData.doorTGOpenWarning = tellTaleData.doorTGOpenWarning;
        emit sigDoorTGTellTaleDataChanged();
    }

    if (m_tellTaleData.doorHoodOpenWarning != tellTaleData.doorHoodOpenWarning) {
        m_tellTaleData.doorHoodOpenWarning = tellTaleData.doorHoodOpenWarning;
        emit sigDoorHoodTellTaleDataChanged();
    }
}
