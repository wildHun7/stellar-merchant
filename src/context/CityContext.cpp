#include "CityContext.h"

namespace sm
{
    void CityContext::onStart(ContextHost&)
    {
        qDebug() << "CityContext::onStart";
    }

    void CityContext::onPause(ContextHost&)
    {
        qDebug() << "CityContext::onPause";
    }

    void CityContext::onResume(ContextHost&)
    {
        qDebug() << "CityContext::onResume";
    }

    void CityContext::handle(const UiAction action, ContextHost& host)
    {

    }

}