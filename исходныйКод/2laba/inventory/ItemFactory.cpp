#include "ItemFactory.h"
#include "HealthPotion.h"
#include "EnergyPotion.h"
#include "AttackPotion.h"

std::unique_ptr<Item> ItemFactory::create(ItemType type) {
    switch (type) {
        case ItemType::HealthPotion:
            return std::make_unique<HealthPotion>();
        case ItemType::EnergyPotion:
            return std::make_unique<EnergyPotion>();
        case ItemType::AttackPotion:
            return std::make_unique<AttackPotion>();
    }
    return nullptr;
}

std::unique_ptr<Item> ItemFactory::createRandomItem() {
    int r = std::rand() % 3;
    return create(static_cast<ItemType>(r));
}