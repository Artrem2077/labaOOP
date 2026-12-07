#include "StatusFactory.h"
#include "Slow.h"
#include "Overload.h"
#include "Burning.h"
#include "Shield.h"
#include "BerserkStatus.h"
#include "StatusConfig.h"
#include "ItemConfig.h"

std::unique_ptr<Status> StatusFactory::create(StatusType type) {
    switch (type) {
        case StatusType::Slow:
            return std::make_unique<Slow>(StatusConfig::SlowTime);
        case StatusType::Overload:
            return std::make_unique<Overload>();
        case StatusType::Burning:
            return std::make_unique<Burning>(
                StatusConfig::BurningTime, StatusConfig::BurningDamagePerTurn);
        case StatusType::Shield:
            return std::make_unique<Shield>(StatusConfig::ShieldArmorValue);
        case StatusType::AttackUp:
            return std::make_unique<BerserkStatus>(
                ItemConfig::AttackPotionTime,ItemConfig::AttackPotionBonus);
    }
    return nullptr;
}

std::unique_ptr<Status> StatusFactory::createFromData(StatusData& data) {
    switch (data.type) {
        case StatusType::Slow:
            return std::make_unique<Slow>(data.param1);
        case StatusType::Overload:
            return std::make_unique<Overload>();
        case StatusType::Burning:
            return std::make_unique<Burning>(data.param1,data.param2);
        case StatusType::Shield:
            return std::make_unique<Shield>(data.param1);
        case StatusType::AttackUp:
            return std::make_unique<BerserkStatus>(data.param1,data.param2);
    }
    return nullptr;
}