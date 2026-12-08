#include <QDebug>
#include "TravelContext.h"
#include "ContextHost.h"
#include "domain/WorldAction.h"

namespace sm
{
    void TravelContext::onStart(ContextHost& host)
    {
        const Result result = host.submit(TravelAction{host.localPlayer(), m_target});
        qDebug() << "TravelContext::onStart";
        host.report(result);
        host.requestPop();
    }

    void TravelContext::onRemove(ContextHost&)
    {
        qDebug() << "TravelContext::onRemove (hak)";
    }

}