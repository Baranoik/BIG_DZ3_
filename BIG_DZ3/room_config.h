#ifndef ROOM_CONFIG_H_
#define ROOM_CONFIG_H_

#include <vector>
#include <string>
#include "constans.h"
#include "entitys.h"

//                                                 структура данных комнаты
struct RoomConfig {
  std::vector<std::string> descriptions;
  int min_gold;
  int max_gold;
  double gold_multiplier;
  bool has_enemies;
};

//                                                 конфигуратор комнат
class RoomConfigs {
private:
  std::vector<RoomConfig> configs;
    
public:
  RoomConfigs();
  
  const RoomConfig& get_config(int room_type) const;
  int get_room_types_count() const;
  
  //                                                 получение базового описания
  std::string get_base_description(int room_type) const;
  
  //                                                 получение случайного описания
  std::string get_random_description(int room_type) const;
};

#endif // ROOM_CONFIG_H_