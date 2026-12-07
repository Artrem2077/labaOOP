#ifndef FACTORYCONFIG_H
#define FACTORYCONFIG_H

namespace FactoryConfig {
    // Опыт за уничтожение фабрики
    constexpr int gainedXP = 250;

    // Размеры фабрики на поле
    constexpr int FactoryHeight = 2;
    constexpr int FactoryWeight = 2;

    // Значения по умолчанию для конструктора
    constexpr int DefaultHealth = 200;
    constexpr int DefaultSpawnPeriod = 5;
}

#endif // FACTORYCONFIG_H