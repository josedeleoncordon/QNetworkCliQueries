#include "wcuuids.h"

#include <QDebug>

WCUUIDs *WCUUIDs::m_instance = nullptr;

WCUUIDs *WCUUIDs::Instance()
{
    if (!m_instance)
        m_instance = new WCUUIDs();
    return m_instance;
}

WCUUIDs::WCUUIDs()
{
    // qDebug() << "WCUUIDs::WCUUIDs";
}

void WCUUIDs::addUUID(QString uuid, int maxFallos)
{
    QMutexLocker l(&_mutex);
    qDebug() << Q_FUNC_INFO << uuid << maxFallos << _lstUUIDs;
    if ( !_lstUUIDs.contains(uuid) )
        _lstUUIDs.append(uuid);
    _fallos[uuid] = 0;
    _maxFallos[uuid] = maxFallos;
}

void WCUUIDs::removeUUID(QString uuid)
{
    QMutexLocker l(&_mutex);
    qDebug() << Q_FUNC_INFO << uuid << _lstUUIDs;
    _lstUUIDs.removeOne(uuid);
    _fallos.remove(uuid);
    _maxFallos.remove(uuid);
}

void WCUUIDs::cancelUUID(QString uuid)
{
    qDebug() << Q_FUNC_INFO << uuid;
    removeUUID(uuid);
    emit uuidCanceled(uuid);
}

void WCUUIDs::setStillAlive(QStringList lst)
{
    //Un uuid se cancela despues de N keepAlive seguidos sin respuesta (MAX_FALLOS o lo indicado en addUUID),
    //no al primero,
    //para que la pagina pueda recargarse (y conservar su uuid) sin que se cancele su tarea
    QStringList cancelar;
    {
        QMutexLocker l(&_mutex);
        for ( const QString &uuid : std::as_const(_lstUUIDs) )
        {
            if ( lst.contains(uuid) )
                _fallos[uuid] = 0;
            else if ( ++_fallos[uuid] >= _maxFallos.value(uuid, MAX_FALLOS) )
                cancelar.append(uuid);
        }

        //se mantiene el comportamiento anterior: los uuid que responden quedan registrados
        for ( const QString &uuid : lst )
            if ( !_lstUUIDs.contains(uuid) )
            {
                _lstUUIDs.append(uuid);
                _fallos[uuid] = 0;
            }
    }

    //fuera del lock: cancelUUID -> removeUUID vuelve a tomar el mutex
    for ( const QString &uuid : std::as_const(cancelar) )
        cancelUUID(uuid);
}

bool WCUUIDs::isAlive(QString uuid)
{
   // qDebug() << Q_FUNC_INFO << uuid << _lstUUIDs;

    if ( uuid.isEmpty() )
        //un uuid en blanco significa que no se ejecuta desde una pagina web. Se regresa true
        return true;

    QMutexLocker l(&_mutex);
    return _lstUUIDs.contains(uuid);
}

bool WCUUIDs::hayPendientes()
{
    QMutexLocker l(&_mutex);
    return !_lstUUIDs.isEmpty();
}
