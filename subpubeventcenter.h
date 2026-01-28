#ifndef SUBPUBEVENTCENTER_H
#define SUBPUBEVENTCENTER_H

#include "subpubEventglobalConfig.h"
#include "subpub_global.h"
#include <QDebug>
#include <QList>
#include <QMap>
#include <QObject>
#include <QReadWriteLock>

#define METHOD_PREFIX "onSubEvent_"

class SUBPUB_EXPORT SubPubEventCenter : public QObject {
    Q_OBJECT
public:
    explicit SubPubEventCenter(QObject* parent = nullptr);

public:
    // subscribe 订阅
    static bool subscribe(QObject* listener, const QByteArray& eventName);
    // publish 发布主题消息
    static bool publish(const QByteArray& eventName,
        Qt::ConnectionType connectionType,
        QGenericArgument val0 = QGenericArgument(),
        QGenericArgument val1 = QGenericArgument(),
        QGenericArgument val2 = QGenericArgument(),
        QGenericArgument val3 = QGenericArgument(),
        QGenericArgument val4 = QGenericArgument(),
        QGenericArgument val5 = QGenericArgument(),
        QGenericArgument val6 = QGenericArgument(),
        QGenericArgument val7 = QGenericArgument(),
        QGenericArgument val8 = QGenericArgument(),
        QGenericArgument val9 = QGenericArgument());
    static inline bool publish(const QByteArray& eventName,
        QGenericArgument val0 = QGenericArgument(),
        QGenericArgument val1 = QGenericArgument(),
        QGenericArgument val2 = QGenericArgument(),
        QGenericArgument val3 = QGenericArgument(),
        QGenericArgument val4 = QGenericArgument(),
        QGenericArgument val5 = QGenericArgument(),
        QGenericArgument val6 = QGenericArgument(),
        QGenericArgument val7 = QGenericArgument(),
        QGenericArgument val8 = QGenericArgument(),
        QGenericArgument val9 = QGenericArgument())
    {
        return publish(eventName, Qt::AutoConnection, val0, val1, val2, val3, val4,
            val5, val6, val7, val8, val9);
    }

    // 取消 订阅者订阅的对应主题
    static void unSubscribe(QObject* listener, const QByteArray& eventName);
    // 取消 订阅者订阅的所有
    static void unAllSubscribe(QObject* listener);
    //取消  订阅者订阅的对应主题
    static void remove(QObject* listener, const QByteArray& eventName);
    // getTopics 获取订阅者所订阅的主题列表
    static QStringList getTopics(QObject* listener);
    // getTopics 获取所订阅的主题列表
    static QMap<QByteArray, QList<QObject*>> getAllTopics();
    //获取当前错误信息
    static inline QString get_Errors()
    {
        return sub_pub_LastError;
    }
    //删除所有订阅
    static inline void clearEvents()
    {
        QWriteLocker locker(&sub_pub_Lock);
        sub_pub_event_pool.clear();
    }

    //得到订阅相应主题 响应函数
    static inline QByteArray methodFormatting(const QByteArray& eventName)
    {
        return METHOD_PREFIX + eventName;
    }

private:
    // 申明所有订阅主题对应的订阅者 map
    static QMap<QByteArray, QList<QObject*>> sub_pub_event_pool;
    // 申明读写锁
    static QReadWriteLock sub_pub_Lock;
    // 申明错误信息
    static QString sub_pub_LastError;
};

#endif // SUBPUBEVENTCENTER_H
