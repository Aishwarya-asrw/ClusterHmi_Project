#ifndef APPLICATION_H
#define APPLICATION_H

#include <QObject>
#include <QGuiApplication>

class QQmlApplicationEngine;
class QQuickWindow;
class VehicleDataReader;
class VehicleDataManager;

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

private:

    explicit Application(int argc, char* argv[]);

    void initUIDataReaders();
    void initVehicleInterfacePlugin();

private:

    static Application* m_self;

    QGuiApplication       m_app;

    QQmlApplicationEngine* m_engine;
    QQuickWindow*          m_window;

    VehicleDataReader*    m_vehicleDataReader;
    VehicleDataManager*   m_vehicleDataManager;
};

#endif