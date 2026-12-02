#ifndef APPLICATION_H
#define APPLICATION_H

#include <QObject>
#include <QGuiApplication>
#include "ResourceHandler.h"

class QQmlApplicationEngine;
class QQuickWindow;
class VehicleDataReader;
class VehicleDataManager;
//class TelltaleUiHandler;
class Application : public QObject
{
    Q_OBJECT

public:

    virtual ~Application();

    static void startApplication(int argc, char* argv[]);
    static Application* getMiApp();

    int exec();

    void setContextProperty(const QString& name, QObject* value);
    void setContextProperty(const QString& name, const QVariant& value);

private slots:

    void onObjectCreated(QObject* object, const QUrl& url);
     void themeResourceAvailable(int id, bool success);

private:

    explicit Application(int argc, char* argv[]);

    void initUIDataReaders();
    void initVehicleInterfacePlugin();
    //void initTelltaleUiHandler(); // <-- ADDED
    void initResourceHandler();

private:

    static Application* m_self;

    QGuiApplication       m_app;

    QQmlApplicationEngine* m_engine;
    QQuickWindow*          m_window;
    bool m_bResourceAvailable;
    bool m_bWindowAvailable;

    VehicleDataReader*    m_vehicleDataReader;
    VehicleDataManager*   m_vehicleDataManager;
    //TelltaleUiHandler*    m_telltaleUiHandler; // <-- ADDED
    ResourceHandler* m_ResourceHandler;

};

#endif