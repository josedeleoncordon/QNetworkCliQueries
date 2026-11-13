#ifndef WCUUIDS_H
#define WCUUIDS_H

#include <QObject>
#include <QMap>
#include <QMutex>

class WCUUIDs : public QObject
{
    Q_OBJECT

public:
    static WCUUIDs *Instance();
    void addUUID(QString);
    void removeUUID(QString);
    void cancelUUID(QString);
    void setStillAlive(QStringList);

    bool isAlive(QString);
    bool hayPendientes();

signals:
    void uuidCanceled(QString);

private:
    explicit WCUUIDs();
    static WCUUIDs *m_instance;

    QStringList _lstUUIDs;
    QMap<QString,int> _fallos;          // keepAlive seguidos sin respuesta por uuid
    static const int MAX_FALLOS = 3;    // ~30 s con keepAlive cada 10 s (permite recargar la pagina)
    QMutex _mutex;                      // isAlive() se llama desde hilos de QueriesThread
};

#endif // WCUUIDS_H
