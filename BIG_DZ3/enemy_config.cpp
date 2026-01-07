#include "enemy_config.h"

//                                                 конструктор конфигуратора
//                                                 да я их сгенерил
EnemyConfigs::EnemyConfigs() {
    //                                                 инициализация конфигов всех типов врагов
    
    //                                                 крыса - половина стат героя 1 уровня
    configs.push_back({
        {22, 0, 0, 5.0},          // BaseStats: armor, hp, mana, damage
        "Giant Rat",            // name
        "Large rodent. Weak but numerous.", // description
        0.5,                    // difficulty (половина от уровня 1)
        false                   // is_boss
    });
    
    //                                                 волк - как герой 1 уровня
    configs.push_back({
        {45, 0, 1, 8.0},          // BaseStats
        "Dire Wolf",            // name
        "Large canine. Fast and aggressive.", // description
        1.0,                    // difficulty (уровень 1)
        false                   // is_boss
    });
    
    //                                                 зомби - как герой 2 уровня
    configs.push_back({
        {50, 0, 2, 12.0},         // BaseStats
        "Zombie",               // name
        "Reanimated corpse. Slow but resilient.", // description
        2.0,                    // difficulty (уровень 2)
        false                   // is_boss
    });
    
    //                                                 скелет - как герой 3 уровня
    configs.push_back({
        {55, 0, 3, 15.0},         // BaseStats
        "Skeleton Warrior",     // name
        "Animated bones. Fragile but precise.", // description
        3.0,                    // difficulty (уровень 3)
        false                   // is_boss
    });
    
    //                                                 гоблин - как герой 4 уровня
    configs.push_back({
        {40, 20, 1, 18.0},        // BaseStats
        "Goblin Shaman",        // name
        "Small humanoid. Uses weak magic.", // description
        4.0,                    // difficulty (уровень 4)
        false                   // is_boss
    });
    
    //                                                 паук - как герой 5 уровня
    configs.push_back({
        {65, 0, 3, 25.0},         // BaseStats
        "Giant Spider",         // name
        "Large arachnid. Venomous and fast.", // description
        5.0,                    // difficulty (уровень 5)
        false                   // is_boss
    });
    
    //                                                 культист - как герой 6 уровня
    configs.push_back({
        {55, 50, 1, 22.0},        // BaseStats
        "Dark Cultist",         // name
        "Worshipper of dark powers. Casts curses.", // description
        6.0,                    // difficulty (уровень 6)
        false                   // is_boss
    });
    
    //                                                 жрец - как герой 7 уровня
    configs.push_back({
        {70, 60, 2, 20.0},        // BaseStats
        "Necromancer Priest",   // name
        "Corrupted cleric. Raises undead.", // description
        7.0,                    // difficulty (уровень 7)
        false                   // is_boss
    });
    
    //                                                 драконорожденный - как герой 8 уровня
    configs.push_back({
        {90, 30, 5, 35.0},        // BaseStats
        "Dragonborn Warrior",   // name
        "Half-dragon humanoid. Tough and strong.", // description
        8.0,                    // difficulty (уровень 8)
        false                   // is_boss
    });
    
    //                                                 виверна - как герой 9 уровня
    configs.push_back({
        {75, 0, 3, 40.0},         // BaseStats
        "Wyvern",               // name
        "Winged serpent. Aerial predator.", // description
        9.0,                    // difficulty (уровень 9)
        false                   // is_boss
    });
    
    //                                                 дракон-босс - сильнее 4 героев 4 уровня
    configs.push_back({
        {300, 100, 10, 25.0},     // BaseStats
        "Ancient Dragon",       // name
        "Elder dragon. Breathes fire and crushes all.", // description
        10.0,                   // difficulty (уровень 10)
        true                    // is_boss (босс!)
    });
}

//                                                 получение конфига по индексу типа
const EnemyStats& EnemyConfigs::getStats(int enemyIndex) const {
    if (enemyIndex >= 0 && enemyIndex < static_cast<int>(configs.size())) {
        return configs[enemyIndex];
    }
    //                                                 возврат конфига по умолчанию при ошибке
    static EnemyStats default_stats = {
        {7, 0, 0, 5},           // BaseStats: armor, hp, mana, damage
        "Rat",                  // name
        "Default enemy",        // description
        0.0,                    // difficulty
        false                   // is_boss
    };
    return default_stats;
}

//                                                 количество типов врагов
int EnemyConfigs::getEnemyCount() const {
    return static_cast<int>(configs.size());
}