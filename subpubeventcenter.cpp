#include "subpubeventcenter.h"

//SubPubEventCenter::SubPubEventCenter()
//{
//}

#include <QWriteLocker>

QMap<QByteArray, QList<QObject*>> SubPubEventCenter::sub_pub_event_pool;
QReadWriteLock SubPubEventCenter::sub_pub_Lock;
QString SubPubEventCenter::sub_pub_LastError;

SubPubEventCenter::SubPubEventCenter(QObject* parent)
    : QObject(parent)
{
}

bool SubPubEventCenter::subscribe(QObject* listener,
    const QByteArray& eventName)
{
    QWriteLocker locker(&sub_pub_Lock);
    if (sub_pub_event_pool.contains(eventName)) {
        if (-1 != sub_pub_event_pool[eventName].indexOf(listener)) {
            sub_pub_LastError = QString("This object is subscribed to this eventName");
            return false;
        }
        sub_pub_event_pool[eventName].push_back(listener);
        return true;
    } else {
        sub_pub_event_pool.insert(eventName, { listener });
        return true;
    }
}

bool SubPubEventCenter::publish(const QByteArray& eventName,
    Qt::ConnectionType connectionType,
    QGenericArgument val0, QGenericArgument val1,
    QGenericArgument val2, QGenericArgument val3,
    QGenericArgument val4, QGenericArgument val5,
    QGenericArgument val6, QGenericArgument val7,
    QGenericArgument val8, QGenericArgument val9)
{
    QReadLocker locker(&sub_pub_Lock);
    if (!sub_pub_event_pool.contains(eventName)) {
        sub_pub_LastError = QString("No objects subscribe to this eventName");
        return false;
    }
    auto methodName = methodFormatting(eventName);
    QStringList errors;

    for (auto listener : sub_pub_event_pool[eventName]) {
        if (!listener) {
            continue;
        }
        auto ret = QMetaObject::invokeMethod(listener, methodName, connectionType,
            val0, val1, val2, val3, val4, val5,
            val6, val7, val8, val9);
        if (!ret)
            errors.append(QString("%1:%2")
                              .arg(listener->metaObject()->className())
                              .arg(listener->objectName()));
    }
    if (errors.isEmpty()) {
        return true;
    }
    sub_pub_LastError = QString("%1 execution failed:[\n").arg(QString(eventName));
    for (auto& err : errors) {
        sub_pub_LastError += QString("%1;\n").arg(err);
    }
    sub_pub_LastError += "]\n";
    return false;
}

void SubPubEventCenter::unSubscribe(QObject* listener,
    const QByteArray& eventName)
{
    QWriteLocker locker(&sub_pub_Lock);
    int index = -1;
    if (sub_pub_event_pool.contains(eventName) && (index = sub_pub_event_pool[eventName].indexOf(listener)) >= 0 && index < sub_pub_event_pool[eventName].count()) {
        sub_pub_event_pool[eventName].takeAt(index);
    }
}

void SubPubEventCenter::unAllSubscribe(QObject* listener)
{
    QWriteLocker locker(&sub_pub_Lock);
    QMapIterator<QByteArray, QList<QObject*>> sub_pub_event_pool_map(
        sub_pub_event_pool);
    while (sub_pub_event_pool_map.hasNext()) {
        sub_pub_event_pool_map.next();
        if (sub_pub_event_pool_map.value().contains(listener)) {
            sub_pub_event_pool[sub_pub_event_pool_map.key()].removeOne(listener);
        }
    }
}

void SubPubEventCenter::remove(QObject* listener, const QByteArray& eventName)
{
    QWriteLocker locker(&sub_pub_Lock);
    QMapIterator<QByteArray, QList<QObject*>> i(sub_pub_event_pool);
    if (sub_pub_event_pool.contains(eventName)) {
        if (sub_pub_event_pool[eventName].indexOf(listener) != -1) {
            sub_pub_event_pool[eventName].removeOne(listener);
        }
    }
}

QStringList SubPubEventCenter::getTopics(QObject* listener)
{
    QStringList topicslist;
    QWriteLocker locker(&sub_pub_Lock);
    QMapIterator<QByteArray, QList<QObject*>> i(sub_pub_event_pool);
    while (i.hasNext()) {
        i.next();
        for (int j = 0; j != i.value().size(); ++j) {
            if (i.value()[j] == listener) {
                topicslist << i.key();
            }
        }
    }
    return topicslist;
}

QMap<QByteArray, QList<QObject*>> SubPubEventCenter::getAllTopics()
{
    QWriteLocker locker(&sub_pub_Lock);
    return sub_pub_event_pool;
}
