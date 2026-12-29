#include <QDebug>
#include <variant>
#include "GameSession.h"
#include "context/CityContext.h"
#include "context/TravelContext.h"
#include "world/map/RandomMapGenerator.h"

namespace sm
{
    GameSession::GameSession(ShipType ship_type, QObject* parent)
    :   QObject(parent)
    ,   m_pricing()
    ,   m_player(Ship(ship_type))
    ,   m_galaxy(RandomMapGenerator{}.generateGalaxy(10, 42, m_pricing))
    ,   m_navigator(m_player, m_galaxy, m_current_system_id, m_player_id,
                  [this](const WorldAction& a) { return applyWorldAction(a); },
                  [this](const Result& r) { emit messageReceived(QString::fromStdString(r.message)); })
    {
        [[maybe_unused]] const bool fueled = m_player.getShip().addCommodity(
            Commodity::Deuterium, getShipInfo(ship_type).starting_fuel);
        m_navigator.start(std::make_unique<CityContext>());
    }

    void GameSession::initialize()
    {
        emitState();
    }

    void GameSession::onUiAction(UiAction action)
    {
        m_navigator.dispatch(action);
        emitState();
    }

    void GameSession::onBuyRequested(Commodity cmdty, int qty)
    {
        m_navigator.report(m_navigator.submit(BuyAction{m_player_id, cmdty, qty}));
        emitState();
    }

    void GameSession::onSellRequested(Commodity cmdty, int qty)
    {
        m_navigator.report(m_navigator.submit(SellAction{m_player_id, cmdty, qty}));
        emitState();
    }

    void GameSession::onTravelRequested(int target)
    {
        m_navigator.open(std::make_unique<TravelContext>(target));
        emitState();
    }

    // --- Private ---

    Result GameSession::applyWorldAction(const WorldAction& action)
    {
        if (const auto* buy = std::get_if<BuyAction>(&action))
        {
            return m_trade.buyCommodity(m_player, currentPlanet(),
                                        buy->commodity, buy->quantity);
        }

        if (const auto* sell = std::get_if<SellAction>(&action))
        {
            return m_trade.sellCommodity(m_player, currentPlanet(),
                                         sell->commodity, sell->quantity);
        }

        if (const auto* travel = std::get_if<TravelAction>(&action))
        {
            Result result = m_travel.travel(m_player, m_galaxy,
                                            m_current_system_id,
                                            travel->target_system_id);
            if (result.success)
            {
                m_current_system_id = travel->target_system_id;
                m_current_planet_id = 0;
            }
            return result;
        }

        return {false, "Unknown action"};
    }

    Planet& GameSession::currentPlanet()
    {
        return m_galaxy.getSystem(m_current_system_id).getPlanets()[m_current_planet_id];
    }

    void GameSession::emitState()
    {
        emit stateChanged(m_player, m_galaxy, m_current_system_id);
    }
}