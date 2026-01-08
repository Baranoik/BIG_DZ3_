#ifndef ENEMY_CONFIG_H_
#define ENEMY_CONFIG_H_

#include<iostream>
#include <vector>
#include"entitys_config.h"

struct EnemyStats {
    BaseStats base;
    std::string name;
    std::string description;
    double difficulty;          // уровень сложности врага
    bool is_boss;       // является ли боссом
};



//                                                 враги
//                                                 при измении внасить роль в список !!!
//                                                 ├─ хранит конфиги всех типов врагов
//                                                 ├─ предоставляет доступ по индексу
//                                                 └─ гарантирует уникальность
//                                                 !! думаю добавить сюда спец абилки в будующем (нет)
class EnemyConfigs {
private:
  std::vector<EnemyStats> configs;
    
public:
  EnemyConfigs();
    
  const EnemyStats& getStats(int enemyIndex) const;

  int get_configs_size() const {
    return static_cast<int>(configs.size());
  };


};

//                                                 список 
enum EnemyType{

  RAT = 0,
  
  WOLF = 1,

  ZOMBIE = 2,

  SKELETON = 3,

  GOBLIN = 4,

  SPIDER = 5,

  CULTIST = 6,

  PRIEST = 7,

  DRAGONBORN = 8,

  WYVERN = 9,

  DRAGON_BOSS = 10,

  STONE_TITAN = 11,
};


#endif //ENEMY_CONFIG_H_