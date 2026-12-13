#ifdef QT_QML_DEBUG
#include <QtQuick>
#endif
#include <sailfishapp.h>
#include <QGuiApplication>
#include <QQuickView>
#include <QQuickItem>
#include <QQmlContext>
#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusMessage>
#include "dbusadaptor.h"
#include <QNetworkConfigurationManager>

int main(int argc, char *argv[])
{
    // SailfishApp::main() will display "qml/harbour-kleinanzeigen-viewer.qml", if you need more
    // control over initialization, you can use:
    //
    //   - SailfishApp::application(int, char *[]) to get the QGuiApplication *
    //   - SailfishApp::createView() to get a new QQuickView * instance
    //   - SailfishApp::pathTo(QString) to get a QUrl to a resource file
    //   - SailfishApp::pathToMainQml() to get a QUrl to the main QML file
    //
    // To display the view, call "show()" (will show fullscreen on device).

   // return SailfishApp::main(argc, argv);
    QScopedPointer<QGuiApplication> app(SailfishApp::application(argc, argv));
    QScopedPointer<QQuickView> view(SailfishApp::createView());

    // get url from argument
    const QStringList urls = app->arguments().mid(1);
    const QString startupUrl = urls.isEmpty() ? QString() : urls.first();

    // register dbus service from OrganizationName and ApplicationName
    const QString serviceName = "com.stoefelz.harbour-kleinanzeigen-viewer";
    const QString objectPath = "/com/stoefelz/harbour_kleinanzeigen_viewer";
    QDBusConnection bus = QDBusConnection::sessionBus();

    DBusAdaptor *adaptor = new DBusAdaptor(view.data());
    ApplicationDBusAdaptor *applicationAdaptor = new ApplicationDBusAdaptor(adaptor);
    if(!bus.registerObject(objectPath, view.data(), QDBusConnection::ExportAdaptors)) {
        qWarning("Could not register the D-Bus object: %s", qPrintable(bus.lastError().message()));
    } else if(!bus.registerService(serviceName)) {
        // if another instance is already running, open the url there
        const QString serviceError = bus.lastError().message();
        if(bus.interface() && bus.interface()->isServiceRegistered(serviceName).value()) {
            QDBusMessage message = QDBusMessage::createMethodCall(
                serviceName, objectPath, "org.freedesktop.Application", urls.isEmpty() ? "Activate" : "Open");
            if(!urls.isEmpty()) {
                message << urls;
            }
            message << QVariantMap();
            const QDBusMessage reply = bus.call(message, QDBus::Block, 3000);
            if(reply.type() == QDBusMessage::ReplyMessage) {
                return 0;
            }
            qWarning("Could not activate the running instance: %s", qPrintable(reply.errorMessage()));
        } else {
            qWarning("Could not register the D-Bus service: %s", qPrintable(serviceError));
        }
    }

    view->rootContext()->setContextProperty("startupUrl", startupUrl);

    auto activateWindow = [view = view.data()]() {
        view->show();
        view->raise();
        view->requestActivate();
    };
    QObject::connect(applicationAdaptor, &ApplicationDBusAdaptor::activationRequested, view.data(), activateWindow);
    QObject::connect(adaptor, &DBusAdaptor::urlReceived, view.data(), [view = view.data(), activateWindow](const QString &url) {
        activateWindow();
        QMetaObject::invokeMethod(view->rootObject(), "handleNewUrl", Q_ARG(QVariant, url));
    });

    QNetworkConfigurationManager networkConfiguration;
    view->rootContext()->setContextProperty(
        "networkConfiguration", &networkConfiguration);
    view->rootContext()->setContextProperty(
        "initialNetworkOnline", networkConfiguration.isOnline());

    view->setSource(SailfishApp::pathToMainQml());
    view->show();
    return app->exec();
}
