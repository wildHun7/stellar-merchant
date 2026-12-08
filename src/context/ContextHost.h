#pragma once

#include <memory>
#include "domain/Result.h"
#include "domain/WorldAction.h"

namespace sm
    {
    class IContext;
    class Player;
    class Galaxy;

    class ContextHost
    {
    public:
        virtual ~ContextHost() = default;

        // stack change requests: queued for execution by ContextNavigator
        virtual void requestPush(std::unique_ptr<IContext> context) = 0;
        virtual void requestPop() = 0;
        virtual void requestReplace(std::unique_ptr<IContext> context) = 0;

        // world state and messaging
        [[nodiscard]] virtual Result submit(const WorldAction& action) = 0;
        virtual void report(const Result& result) = 0;

        // read-only inspection
        [[nodiscard]] virtual PlayerId localPlayer() const = 0;
        [[nodiscard]] virtual const Player& player() const = 0;
        [[nodiscard]] virtual const Galaxy& galaxy() const = 0;
        [[nodiscard]] virtual int currentSystemId() const = 0;
    };
}