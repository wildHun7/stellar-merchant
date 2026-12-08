#pragma once

#include "domain/UiAction.h"

namespace sm
{
    class ContextHost;

    class IContext
    {
    public:
        virtual ~IContext() = default;
        virtual void onStart(ContextHost&) {}
        virtual void onPause(ContextHost&) {}
        virtual void onResume(ContextHost&) {}
        virtual void onRemove(ContextHost&) {}
        virtual void handle(const UiAction, ContextHost&) = 0;
    };
}
