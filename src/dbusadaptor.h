#ifndef DBUSADAPTOR_H
#define DBUSADAPTOR_H

#include <QObject>
#include <QDBusAbstractAdaptor>
#include <QStringList>
#include <QVariantMap>

class DBusAdaptor : public QDBusAbstractAdaptor {
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "com.stoefelz.kleinanzeigende")

public:
    explicit DBusAdaptor(QObject *parent = nullptr);
public slots:
    Q_NOREPLY void openUrl(const QStringList &urls);
signals:
    void urlReceived(const QString &url);
};

class ApplicationDBusAdaptor : public QDBusAbstractAdaptor {
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.freedesktop.Application")

public:
    explicit ApplicationDBusAdaptor(DBusAdaptor *urlAdaptor);
public slots:
    void Activate(const QVariantMap &platformData);
    void Open(const QStringList &urls, const QVariantMap &platformData);
signals:
    void activationRequested();
private:
    DBusAdaptor *urlAdaptor;
};

#endif // DBUSADAPTOR_H
