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

    static constexpr int MAX_FALLOS = 3;                 //~30 s con keepAlive cada 10 s (permite recargar la pagina)
    static constexpr int MAX_FALLOS_MANTENIMIENTO = 720; //~2 h: tareas de ventanas de mantenimiento donde el navegador
                                                     //puede quedar desconectado mientras se trabaja en la red

    void addUUID(QString uuid, int maxFallos = MAX_FALLOS);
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
    QMap<QString,int> _maxFallos;       // fallos tolerados por uuid antes de cancelarlo
    QMutex _mutex;                      // isAlive() se llama desde hilos de QueriesThread
};

#endif // WCUUIDS_H
