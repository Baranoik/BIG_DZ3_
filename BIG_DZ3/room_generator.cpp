#include "room_generator.h"
#include <random>

std::random_device generator_rd;
std::default_random_engine generator_gen(generator_rd());

RoomConfigs RoomGenerator::room_configs;

std::vector<EnemyType> RoomGenerator::generate_enemies(int avg_level,  bool is_boss_room) {
  std::vector<EnemyType> enemies;
  double max_difficulty = avg_level * SQUAD_SIZE;
  double current_difficulty = 0.0;


  if (is_boss_room) {
  std::vector<EnemyType> boss_list;
  
  EnemyConfigs temp_config;
  int enemy_types_count = temp_config.get_configs_size();
  
  for (int i = 0; i < enemy_types_count; i++) {
    EnemyType enemy_type = static_cast<EnemyType>(i);
    const EnemyStats& stats = Enemy::get_enemy_stats(enemy_type);
    
    if (stats.is_boss) {
      boss_list.push_back(enemy_type);
    }
  }
  
  if (!boss_list.empty()) {
    std::uniform_int_distribution<> boss_dist(0, boss_list.size() - 1);
    enemies.push_back(boss_list[boss_dist(generator_gen)]);
  } else {

    enemies.push_back(DRAGON_BOSS);
  }
  
  return enemies;
  }


  std::vector<EnemyType> available_enemies;

  EnemyConfigs temp_config;
  int enemy_types_count = temp_config.get_configs_size();
  for (int i = 0; i < enemy_types_count; i++) {
    EnemyType enemy_type = static_cast<EnemyType>(i);
    const EnemyStats& stats = Enemy::get_enemy_stats(enemy_type);
    
    if (!stats.is_boss && stats.difficulty <= avg_level * 2.0) {
      available_enemies.push_back(enemy_type);
    }
  }



  if (available_enemies.empty()) {
    available_enemies.push_back(RAT);
 }


  std::uniform_int_distribution<> count_dist(1, 4);
  int max_enemies = count_dist(generator_gen);


  EnemyType current_enemy = RAT;
 double current_enemy_diff = 0.5;


  for (EnemyType enemy_type : available_enemies) {
    const EnemyStats& stats = Enemy::get_enemy_stats(enemy_type);
    if (stats.difficulty < current_enemy_diff) {
      current_enemy = enemy_type;
      current_enemy_diff = stats.difficulty;
    }
  }


  int last_generated_value = 1;
  int enemies_generated = 0;

  while (enemies_generated < max_enemies && current_difficulty < max_difficulty) {
    //                                                 генерируем число от 1 до avg_level
    std::uniform_int_distribution<> level_dist(last_generated_value, avg_level);
    int target_value = level_dist(generator_gen);
    
    //                                                 ищем врага с ближайшей сложностью к target_value
    EnemyType best_match = current_enemy;
    double best_diff = 100.0;
    double best_enemy_diff = current_enemy_diff;
    
    for (EnemyType enemy_type : available_enemies) {
      const EnemyStats& stats = Enemy::get_enemy_stats(enemy_type);
      double enemy_diff = stats.difficulty;
        
        //                                                 разница между сложностью врага и целевым значением
      double diff = enemy_diff - target_value;
      if (diff < 0) diff = -diff;
        
      if (diff < best_diff && 
        current_difficulty + enemy_diff <= max_difficulty &&
        enemy_diff >= last_generated_value) {
            
        best_diff = diff;
        best_match = enemy_type;
         best_enemy_diff = enemy_diff;
      }
    }
    
    //                                                 проверяем, можем ли добавить этого врага
    if (current_difficulty + best_enemy_diff <= max_difficulty) {
      enemies.push_back(best_match);
      current_difficulty += best_enemy_diff;
      enemies_generated++;
      last_generated_value = static_cast<int>(best_enemy_diff);
      current_enemy = best_match;
      current_enemy_diff = best_enemy_diff;
    }
    else {
      break; // если не можем добавить, прекращаем
    }
    
    //                                                 если достигли лимита сложности, останавливаемся
    if (current_difficulty >= max_difficulty * 0.8) {
      break;
    }
  }

//                                                 5. Гарантируем хотя бы одного врага
  if (enemies.empty()) {
    enemies.push_back(RAT);
  }

return enemies;
}

/*                                                 Отображение плашки комнаты
                                                   ├─ отображение плашки комнаты
                                                   ├─ форматирование под OUTPUT_WIDTH
                                                   ├─ цветовая схема через SETUP_BASE_COLOR
                                                   ❘
                                                   ├─ показывает тип комнаты
                                                   ├─ описание
                                                   ├─ сложность (для боевых)
                                                   └─ количество врагов
*/
void show_room_banner(int room_type, const std::string& description, double total_difficulty, int enemy_count) {
  SETUP_BASE_COLOR;
  std::cout << "\n==================================\n";
  
  std::string room_type_str;
  switch(room_type) {
    case EMPTY_ROOM: room_type_str = "Empty Room"; break;
    case TREASURE_ROOM: room_type_str = "Treasure Room"; break;
    case BATTLE_ROOM: room_type_str = "Battle Room"; break;
  }
  
  std::string type_line = room_type_str + " ";
  type_line.resize(OUTPUT_WIDTH, '=');
  std::cout << type_line << "\n";
  
  std::string desc_line = description + " ";
  desc_line.resize(OUTPUT_WIDTH, '=');
  std::cout << desc_line << "\n";
  
  if (room_type == BATTLE_ROOM) {
    std::string diff_line = "Difficulty: " + std::to_string(total_difficulty) + " ";
    diff_line.resize(OUTPUT_WIDTH, '=');
    std::cout << diff_line << "\n";
      
    std::string enemy_line = "Enemies: " + std::to_string(enemy_count) + " ";
    enemy_line.resize(OUTPUT_WIDTH, '=');
    std::cout << enemy_line << "\n";
  }
  
  std::cout << "==================================\n";
  system("sleep 1");
}


Room RoomGenerator::generate_room(int room_type, int avg_level) {
  Room room;
  
  const RoomConfig& config = room_configs.get_config(room_type);
  
  room.description = room_configs.get_random_description(room_type);
  room.has_enemies = config.has_enemies;
  room.has_treasure = (room_type == TREASURE_ROOM);
  
  bool is_boss_room = (room_type == BOSS_ROOM);
  room.is_boss_room = is_boss_room;
  
  if (room.has_enemies) {
    room.enemies = generate_enemies(avg_level, is_boss_room);
    room.total_difficulty = 0.0;
    
    for (EnemyType enemy_type : room.enemies) {
      const EnemyStats& stats = Enemy::get_enemy_stats(enemy_type);
      room.total_difficulty += stats.difficulty;
    }
    room.gold_reward = 0;
    
    if (is_boss_room) {
      const EnemyStats& boss_stats = Enemy::get_enemy_stats(room.enemies[0]);
      
      GAME_MESSAGE("!!! BOSS BATLE !!!");

    } 
    
    else {
      show_room_banner(room_type, room.description, room.total_difficulty, room.enemies.size());
    }
    
    std::vector<Enemy*> battle_enemies;
    for (EnemyType enemy_type : room.enemies) {
      battle_enemies.push_back(new Enemy(enemy_type));
    }
    
    batle(battle_enemies);
    
    for (auto enemy : battle_enemies) {
      delete enemy;
    }
    
  } else {
    room.enemies.clear();
    room.total_difficulty = 0.0;
  }
  
  if (room.has_treasure || is_boss_room) {
    std::uniform_int_distribution<> gold_dist(config.min_gold, config.max_gold);
    room.gold_reward = gold_dist(generator_gen);
    
    if (avg_level > 1) {
      room.gold_reward = static_cast<int>(room.gold_reward * avg_level * config.gold_multiplier);
    }
    
    if (is_boss_room) {
      GAME_MESSAGE("! BOSS  FALLEN !");
    } 
    
    else {
      std::cout << "Found " << room.gold_reward << " gold!\n";
    }
    std::cout << "==================================\n";
    system("sleep 1");
  } 
  
  else if (!room.has_enemies) {
    room.gold_reward = 0;
    show_room_banner(room_type, room.description, 0, 0);
  }
  
  return room;
}

//                                                 ==========================================================
//                                                                                   генерация комна с типами


Room RoomGenerator::generate_random_room(int avg_level) {
  std::uniform_int_distribution<> type_dist(1, 100);
  int canse = type_dist(generator_gen);
    
  if (canse <= TREASURE_ROOM_CANSE){
      return generate_room(TREASURE_ROOM, avg_level);}

  canse -= TREASURE_ROOM_CANSE;

  if (canse <= BATTLE_ROOM_CANSE){
    return generate_room(BATTLE_ROOM, avg_level);
  }

  return generate_room(EMPTY_ROOM, avg_level);

}

Room RoomGenerator::generate_battle_room(int avg_level) {
  return generate_room(BATTLE_ROOM, avg_level);
}

Room RoomGenerator::generate_treasure_room(int avg_level) {
  return generate_room(TREASURE_ROOM, avg_level);
}

Room RoomGenerator::generate_empty_room(int avg_level) {
  return generate_room(EMPTY_ROOM, avg_level);
}