#include "Application.h"
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickWindow>
#include <QMetaObject>
#include <QUrl>
#include "vehicleDataReader/VehicleDataReader.h"
#include "VehicleDataManager.h"
#include <QThread>

Application* Application::m_self = nullptr;

Application::Application(int argc, char* argv[])
    : QObject(nullptr)
    , m_app(argc, argv)
    , m_engine(nullptr)
    , m_window(nullptr)
    , m_vehicleDataReader(nullptr)
    , m_vehicleDataManager(nullptr)
    , m_ResourceHandler(nullptr)
    , m_bResourceAvailable(false)
{
    qInfo("Application::Application");
    m_engine = new QQmlApplicationEngine();
    setContextProperty("hmiApp", this);
    initResourceHandler();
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
     qDebug() << "Application::initVehicleInterfacePlugin" << "| Thread ID:" << QThread::currentThreadId();

    m_vehicleDataManager = new VehicleDataManager();
}

void Application::initResourceHandler()
{
    qDebug() << "Application::initResourceHandler" << "| Thread ID:" << QThread::currentThreadId();
    m_ResourceHandler = new ResourceHandler;
    setContextProperty("uiResource", m_ResourceHandler);
    connect(m_ResourceHandler,&ResourceHandler::themeJsonLoaded,m_ResourceHandler,&ResourceHandler::loadThemeResource);
    connect(m_ResourceHandler,&ResourceHandler::rccLoaded,this,&Application::themeResourceAvailable);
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
    m_bWindowAvailable = true;
    if(m_bResourceAvailable)
    {
        QMetaObject::invokeMethod(m_window, "applicationInitialized");
    }
}

void Application::themeResourceAvailable(int id, bool success)
{
    qInfo("Application::themeResourceAvailable id=",id,"Thread ID:" , QThread::currentThreadId());
    m_bResourceAvailable = true;
    if(m_bWindowAvailable && m_window)
    {        
        QMetaObject::invokeMethod(m_window, "applicationInitialized");
    }
}

Application::~Application()
{
    qInfo("Application::~Application");
    if(m_vehicleDataReader)
    {
        delete m_vehicleDataReader;
        m_vehicleDataReader = nullptr;
    }
    if (m_vehicleDataManager)
    {
        delete m_vehicleDataManager;
        m_vehicleDataManager = nullptr;
    }
    if (m_engine)
    {
        delete m_engine;
        m_engine = nullptr;
    }
    if (m_ResourceHandler)
    {
        delete m_ResourceHandler;
        m_ResourceHandler = nullptr;
    }
    m_window = nullptr;
}
