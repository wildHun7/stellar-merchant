#include "ContextNavigator.h"
#include "ContextHost.h"

namespace sm
{
    ContextNavigator::ContextNavigator(const Player& player, const Galaxy& galaxy,
                                   const int& current_system_id, PlayerId local_player,
                                   WorldFn world, ReportFn reporter)
    : m_player(player)
    , m_galaxy(galaxy)
    , m_current_system_id(current_system_id)
    , m_local_player(local_player)
    , m_world(std::move(world))
    , m_reporter(std::move(reporter))
    {   }

    // --- API session ---

    void ContextNavigator::start(std::unique_ptr<IContext> first)
    {
        requestPush(std::move(first));
        executePending();
    }

    void ContextNavigator::open(std::unique_ptr<IContext> context)
    {
        requestPush(std::move(context));
        executePending();
    }

    void ContextNavigator::dispatch(UiAction action)
    {
        if (!m_context_stack.empty())
            m_context_stack.back()->handle(action, *this);
        executePending();
    }


    // --- ContextHost: stack requests ---

    void ContextNavigator::requestPush(std::unique_ptr<IContext> context)
    {
        m_context_pending.push(PendingOp{PendingOp::Command::Push, std::move(context)});
    }

    void ContextNavigator::requestPop()
    {
        m_context_pending.push(PendingOp{PendingOp::Command::Pop, nullptr});
    }

    void ContextNavigator::requestReplace(std::unique_ptr<IContext> context)
    {
        m_context_pending.push(PendingOp{PendingOp::Command::Replace, std::move(context)});
    }


    // --- ContextHost: world and player feedback ---

    Result ContextNavigator::submit(const WorldAction& action)
    {
        return m_world(action);
    }

    void ContextNavigator::report(const Result& result)
    {
        m_reporter(result);
    }


    // --- ContextHost: read-only view for previews ---

    PlayerId ContextNavigator::localPlayer() const
    {
        return m_local_player;
    }

    const Player& ContextNavigator::player() const
    {
        return m_player;
    }

    const Galaxy& ContextNavigator::galaxy() const
    {
        return m_galaxy;
    }

    int ContextNavigator::currentSystemId() const
    {
        return m_current_system_id;
    }


    // --- Applies queued stack requests ---

    void ContextNavigator::executePending()
    {
        // Executes queued push/pop/replace requests on the real stack and launches
        // lifecycle hooks (onPause/onStart/onRemove/onResume).
        // Called only after a context method has returned, so no context is ever
        // destroyed while one of its own methods is still running.

        while(!m_context_pending.empty())
        {
            auto op = std::move(m_context_pending.front());
            m_context_pending.pop();

            switch(op.cmd)
            {
            case PendingOp::Command::Push:
            {
                if (!op.context)
                    break;
                //
                if(!m_context_stack.empty())
                    m_context_stack.back()->onPause(*this);     // *this = ContextHost interface
                //
                m_context_stack.emplace_back(std::move(op.context));
                //
                m_context_stack.back()->onStart(*this);
                break;
            }
            case PendingOp::Command::Pop:
            {
                //
                if(m_context_stack.empty())
                    break;
                //
                m_context_stack.back()->onRemove(*this);
                //
                m_context_stack.pop_back();
                //
                if(!m_context_stack.empty())
                    m_context_stack.back()->onResume(*this);
                break;
            }
            case PendingOp::Command::Replace:
                {
                if (!op.context)
                    break;
                //
                if (!m_context_stack.empty())
                {
                    m_context_stack.back()->onRemove(*this);
                    m_context_stack.pop_back();
                }
                //
                m_context_stack.emplace_back(std::move(op.context));
                m_context_stack.back()->onStart(*this);
                break;
                }
            }
        }
    }
}