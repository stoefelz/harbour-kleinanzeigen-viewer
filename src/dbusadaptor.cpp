#include "dbusadaptor.h"

DBusAdaptor::DBusAdaptor(QObject *parent) : QDBusAbstractAdaptor(parent) {}

void DBusAdaptor::openUrl(const QStringList &urls) {
    if(!urls.isEmpty()) {
        emit urlReceived(urls.first());
    }
}

ApplicationDBusAdaptor::ApplicationDBusAdaptor(DBusAdaptor *urlAdaptor)
    : QDBusAbstractAdaptor(urlAdaptor->parent()), urlAdaptor(urlAdaptor) {}

void ApplicationDBusAdaptor::Activate(const QVariantMap &) {
    emit activationRequested();
}

void ApplicationDBusAdaptor::Open(const QStringList &urls, const QVariantMap &platformData) {
    if(urls.isEmpty()) {
        Activate(platformData);
    } else {
        urlAdaptor->openUrl(urls);
    }
}
