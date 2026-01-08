#include "room_config.h"
#include <random>

std::random_device room_rd;
std::default_random_engine room_gen(room_rd());

//                                                 конструктор конфигуратора комнат
/*
                                                   static RoomConfig default_config = {
                                                   {"Unknown room"},        :: вектор c описаниями первое это базавое остальное для разнообразия
                                                   0,                       :: min_gold
                                                   0,                       :: max_gold
                                                   0.0,                     :: gold_multiplier
                                                   false                    :: has_enemies
                                                   };
*/
RoomConfigs::RoomConfigs() {
  //                                                 пустая комната
  configs.push_back({
    {  
        "An empty room",
        "An empty chamber", "A quiet room", "Abandoned hall", "Silent corridor", 
        "Dusty room", "Empty stone chamber", "Forgotten room", "Vacant hall", "Deserted corridor"
    },
    0,
    0,
    0.0,
    false
  });
  
  //                                                 комната с сокровищем
  configs.push_back({
    {
        "A treasure room",
        "Treasure chest found!", "Hidden gold!", "Shiny coins!", "Valuable loot!",
        "Rich rewards!", "Golden treasure!", "Coin hoard discovered!", "Precious gems!", "Ancient riches!"
    },
    3,
    400,
    1.0,
    false
  });
  
  //                                                 боевая комната
  configs.push_back({
    {                        
        "A battle room",     
        "Enemies approach!", "Battle awaits!", "Hostile creatures!", "Combat room!",
        "Dangerous foes!", "Monsters attack!",  "Fight for survival!", "Enemy ambush!", "Creatures attack!"
    },
    0,                       
    0,                       
    0.0,                     
    true                     
  });

  //                                                 комната с боссом
  configs.push_back({
    {
        "Boss chamber",
        "Final challenge!", "The master appears!", "Ultimate battle!", "Lord's lair!",
        "Throne of evil!", "Champion's arena!", "Sanctum of power!", "Hall of the fallen!"
    },
    1000,
    5000,
    3.0,
    true
  });
}

const RoomConfig& RoomConfigs::get_config(int room_type) const {
  if (room_type >= 0 && room_type < static_cast<int>(configs.size())) {
    return configs[room_type];
  }
  

  static RoomConfig default_config = {
    {"Unknown room"},        
    0,                       
    0,                       
    0.0,                     
    false                    
  };
  return default_config;
}

int RoomConfigs::get_room_types_count() const {
  return static_cast<int>(configs.size());
}


std::string RoomConfigs::get_base_description(int room_type) const {
  const RoomConfig& config = get_config(room_type);
  if (!config.descriptions.empty()) {
    return config.descriptions[0]; // Нулевой элемент - базовое описание
  }
  return "Unknown room";
}

std::string RoomConfigs::get_random_description(int room_type) const {
  const RoomConfig& config = get_config(room_type);
  
  if (config.descriptions.empty()) {
    return "Empty room";
  }
  
  //                                                 случайно выбираем описание из вектора 
  std::uniform_int_distribution<> desc_dist(1, config.descriptions.size() - 1);
  int r = desc_dist(room_gen);
  
  return config.descriptions[r];
}