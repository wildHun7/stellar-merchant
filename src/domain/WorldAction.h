#pragma once

#include <variant>
#include "Commodity.h"

namespace sm
{
    using PlayerId = int;

    struct BuyAction    { PlayerId player; Commodity commodity; int quantity; };
    struct SellAction   { PlayerId player; Commodity commodity; int quantity; };
    struct TravelAction { PlayerId player; int target_system_id; };
    using WorldAction = std::variant<BuyAction, SellAction, TravelAction>;
}