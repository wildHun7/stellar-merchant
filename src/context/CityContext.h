#pragma once

#include "IContext.h"
#include <QDebug>

namespace sm
{
    class CityContext : public IContext
    {
    public:
        void onStart(ContextHost& host) override;
        void onPause(ContextHost& host) override;
        void onResume(ContextHost& host) override;

        void handle(const UiAction action, ContextHost& host) override;
    };
}
