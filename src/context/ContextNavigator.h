#pragma once

#include "ContextHost.h"
#include "IContext.h"
#include <functional>
#include <queue>
#include <vector>

namespace sm
    {
    class ContextNavigator : public ContextHost
    {
    public:
        using WorldFn  = std::function<Result(const WorldAction&)>;
        using ReportFn = std::function<void(const Result&)>;

        ContextNavigator(const Player& player, const Galaxy& galaxy,
                     const int& current_system_id, PlayerId local_player,
                     WorldFn world, ReportFn reporter);

        // --- Session API: used by GameSession only ---
        void start(std::unique_ptr<IContext> first);    // first context on an empty stack
        void open(std::unique_ptr<IContext> context);   // requestPush + executePending
        void dispatch(UiAction action);

        // --- ContextHost: stack requests (only queued) ---
        void requestPush(std::unique_ptr<IContext> context) override;
        void requestPop() override;
        void requestReplace(std::unique_ptr<IContext> context) override;

        // --- ContextHost: world and player feedback ---
        [[nodiscard]] Result submit(const WorldAction& action) override;
        void report(const Result& result) override;

        // --- ContextHost: read-only view for previews ---
        [[nodiscard]] PlayerId localPlayer() const override;
        [[nodiscard]] const Player& player() const override;
        [[nodiscard]] const Galaxy& galaxy() const override;
        [[nodiscard]] int currentSystemId() const override;

    private:
        // --- Applies queued stack requests ---
        void executePending();

        struct PendingOp
        {
            enum class Command { Push, Pop, Replace } cmd;
            std::unique_ptr<IContext> context;
        };

        // --- Stack state ---
        std::vector<std::unique_ptr<IContext>> m_context_stack;
        std::queue<PendingOp> m_context_pending;

        // --- Borrowed from GameSession (not owned) ---
        const Player& m_player;
        const Galaxy& m_galaxy;
        const int&    m_current_system_id;
        PlayerId      m_local_player;

        // --- Callbacks into GameSession ---
        WorldFn       m_world;
        ReportFn      m_reporter;
    };
}