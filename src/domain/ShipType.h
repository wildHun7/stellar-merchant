#pragma once

#include <string_view>
#include <array>

namespace sm
{
    enum class ShipType
    {
        Shuttle,
        Freighter,
        Interceptor
    };

    struct ShipInfo
    {
        ShipType type;
        std::string_view name;
        float cargo_capacity;
        float fuel_consumption;
        int starting_fuel;       // units of Deuterium at game start
    };

    inline constexpr std::array<ShipInfo, 3> kShips
    {{
        { ShipType::Shuttle,     "Shuttle",     450.0f, 1.0f, 80 },
        { ShipType::Freighter,   "Freighter",   600.0f, 2.0f, 100 },
        { ShipType::Interceptor, "Interceptor", 300.0f, 0.5f, 60 },
    }};

    constexpr const ShipInfo& getShipInfo(ShipType type)
    {
        for (const auto& info : kShips)
        {
            if (info.type == type)
                return info;
        }
        return kShips[0]; // unreachable
    }
}