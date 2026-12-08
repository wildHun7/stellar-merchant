#pragma once

#include <QDebug>
#include "IContext.h"

namespace sm
{
    class TravelContext : public IContext
    {
    public:
        explicit TravelContext(int target_system_id) : m_target(target_system_id) {}

        void onStart(ContextHost& host) override;
        void onRemove(ContextHost&) override;
        void handle(const UiAction, ContextHost&) override {}   // w locie gracz nic nie robi

    private:
        int m_target;
    };
}