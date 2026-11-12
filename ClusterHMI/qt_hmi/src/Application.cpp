#include "Application.h"

#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickWindow>
#include <QMetaObject>
#include <QUrl>

#include "vehicleDataReader/VehicleDataReader.h"
#include "VehicleDataManager.h"

Application* Application::m_self = nullptr;

Application::Application(int argc, char* argv[])
    : QObject(nullptr)
    , m_app(argc, argv)
    , m_engine(nullptr)
    , m_window(nullptr)
    , m_vehicleDataReader(nullptr)
    , m_vehicleDataManager(nullptr)
{
    qInfo("Application::Application");
    m_engine = new QQmlApplicationEngine();
    setContextProperty("hmiApp", this);
    initVehicleInterfacePlugin();
    initUIDataReaders();
    connect(m_engine,&QQmlApplicationEngine::objectCreated,this,&Application::onObjectCreated);

    m_engine->load(QUrl(QStringLiteral("qrc:/uiPresenters/Main.qml")));
    m_app.setApplicationDisplayName("ClusterHMI");
    m_app.setApplicationVersion("1.0");
    m_app.setApplicationName("HMI");
    m_app.setOrganizationName("ASRW");
    m_app.setOrganizationDomain("Automotive");
}

Application::~Application()
{
    qInfo("Application::~Application");
    delete m_vehicleDataReader;
    m_vehicleDataReader = nullptr;
    delete m_vehicleDataManager;
    m_vehicleDataManager = nullptr;
    delete m_engine;
    m_engine = nullptr;
    m_window = nullptr;
}

void Application::startApplication(int argc, char* argv[])
{
    qInfo("Application::startApplication");

    if(!m_self)
        m_self = new Application(argc, argv);

    m_self->exec();
}

Application* Application::getMiApp()
{
    return m_self;
}

int Application::exec()
{
    return m_app.exec();
}

void Application::setContextProperty(const QString& name, QObject* value)
{
    if(m_engine)
        m_engine->rootContext()->setContextProperty(name, value);
}

void Application::setContextProperty(const QString& name, const QVariant& value)
{
    if(m_engine)
        m_engine->rootContext()->setContextProperty(name, value);
}

void Application::initUIDataReaders()
{
    qInfo("Application::initUIDataReaders");

    m_vehicleDataReader = new VehicleDataReader();

    setContextProperty("vehicleDataReader", m_vehicleDataReader);

    m_vehicleDataReader->startTimer(16);
}

void Application::initVehicleInterfacePlugin()
{
    qInfo("Application::initVehicleInterfacePlugin");

    m_vehicleDataManager = new VehicleDataManager();
}

void Application::onObjectCreated(QObject* object, const QUrl& url)
{
    Q_UNUSED(url)

    qInfo("Application::onObjectCreated");

    if(!object)
    {
        qCritical("Failed to create QML root object");
        return;
    }

    m_window = qobject_cast<QQuickWindow*>(object);

    if(!m_window)
    {
        qCritical("Root object is not QQuickWindow");
        return;
    }

    m_window->setWidth(1920);
    m_window->setHeight(720);

    m_window->show();
    m_window->showNormal();

    QMetaObject::invokeMethod(m_window, "applicationInitialized");
}
