#include "enemy_config.h"

EnemyConfigs::EnemyConfigs() {
  
  //                                                 крыса
  configs.push_back({
    {7, 0, 0, 5},                                     // BaseStats: armor, hp, mana, damage
    "Rat",                                            // name
    "Large rodent. Weak but numerous.",               // description
    0.0,                                              // difficulty
    false                                             // is_boss

  });
  
  //                                                 волк
  configs.push_back({
    {20, 0, 1, 8.0},
    "Dire Wolf",
    "Large canine. Fast and aggressive.",
    1.0,
    false
  });
  
  //                                                 зомби
  configs.push_back({
    {30, 0, 2, 12.0},
    "Zombie",
    "Reanimated corpse. Slow but resilient.",
    2.0,
    false
  });
  
  //                                                 скелет
  configs.push_back({
    {40, 0, 3, 15.0},
    "Skeleton Warrior",
    "Animated bones. Fragile but precise.",
    3.0,
    false
  });
  
  //                                                 гоблин
  configs.push_back({
    {40, 20, 1, 18.0},
    "Goblin Shaman",
    "Small humanoid. Uses weak magic.",
    4.0,
    false
  });
  
  //                                                 паук
  configs.push_back({
    {65, 0, 3, 25.0},
    "Giant Spider",
    "Large arachnid. Venomous and fast.",
    5.0,
    false
  });
  
  //                                                 культист
  configs.push_back({
    {55, 50, 1, 22.0},
    "Dark Cultist",
    "Worshipper of dark powers. Casts curses.",
    6.0,
    false
  });
  
  //                                                 жрец
  configs.push_back({
    {70, 60, 2, 20.0},
    "Necromancer Priest",
    "Corrupted cleric. Raises undead.",
    7.0,
    false
  });
  
  //                                                 драконорожденный
  configs.push_back({
    {90, 30, 5, 35.0},
    "Dragonborn Warrior",
    "Half-dragon humanoid. Tough and strong.",
    8.0,
    false
  });
  
  //                                                 виверна
  configs.push_back({
    {75, 0, 3, 40.0},
    "Wyvern",
    "Winged serpent. Aerial predator.",
    9.0,
    false
  });
  
  //                                                 дракон-босс
  configs.push_back({
    {300, 100, 10, 25.0},
    "Ancient Dragon",
    "Elder dragon. Breathes fire and crushes all.",
    10.0,
    true
  });
  
  //                                                 каменный титан
  configs.push_back({
    {400, 50, 5, 40.0},
    "Stone Titan",
    "Giant elemental. Smashes everything.",
    13.0,
    true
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
