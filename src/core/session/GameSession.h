#pragma once

#include <QObject>
#include <QString>
#include "context/ContextNavigator.h"
#include "domain/Commodity.h"
#include "domain/ShipType.h"
#include "domain/UiAction.h"
#include "domain/WorldAction.h"
#include "entities/Player.h"
#include "pricing/StandardPricing.h"
#include "systems/TradeSystem.h"
#include "systems/TravelSystem.h"
#include "world/Galaxy.h"

namespace sm
    {
    class GameSession : public QObject
    {
        Q_OBJECT
    public:
        explicit GameSession(ShipType ship_type, QObject* parent = nullptr);

    public slots:
        void initialize();
        void onUiAction(UiAction action);
        void onBuyRequested(Commodity commodity, int quantity);
        void onSellRequested(Commodity commodity, int quantity);
        void onTravelRequested(int target_system_id);

    signals:
        void stateChanged(const Player& player, const Galaxy& galaxy, int current_system_id);
        void messageReceived(const QString& message);

    private:
        Result applyWorldAction(const WorldAction& action);
        Planet& currentPlanet();
        void emitState();

        StandardPricing m_pricing;
        Player m_player;
        Galaxy m_galaxy;
        PlayerId m_player_id{0};
        int m_current_system_id{0};
        int m_current_planet_id{0};
        TradeSystem m_trade;
        TravelSystem m_travel;
        ContextNavigator m_navigator;   // ostatni
    };
}