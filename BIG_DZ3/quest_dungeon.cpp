#include "quest_dungeon.h"
#include "batle.h"
#include "console_body.h"
#include <iostream>
#include <random>

QuestDungeon::QuestDungeon(QuestType type) {
  QuestConfigs configs;
  config = configs.get_config(static_cast<int>(type));
  
  avg_level = BASE.get_avglv();
  
  current_room = 0;
  rooms.clear();
}

bool QuestDungeon::offer_retreat() {
  SETUP_BASE_COLOR;
  std::cout << "\n==================================\n";
  std::cout << "Retreat (r) - get partial reward =\n";

  std::cout << "==================================\n";
  
  char choice = State::cin();
  
  if (choice == 'r' || choice == 'R') {
    GAME_MESSAGE("Retreating from dungeon...");
    return true;
  }
  
  return false;
}

bool QuestDungeon::check_battle_defeat() const {
  for (int i = 1; i <= SQUAD_SIZE; i++) {
    Hero* hero = PLAYER.get_squad(i);
    if (hero != nullptr && hero->get_curent_hp() > 0) {
      return false;
    }
  }
  return true;
}

char QuestDungeon::run() {
  if (check_battle_defeat()) {
    GAME_MESSAGE("No living heroes !");
    return 'l';
  }
  
  for (int room_num = 0; room_num < config.room_count; room_num++) {
    
    bool is_last = (room_num == config.room_count - 1);
    Room room;
    
    if (config.is_final_boss && is_last) {
      room = RoomGenerator::generate_room(BOSS_ROOM, avg_level);
    } else {
      room = RoomGenerator::generate_random_room(avg_level);
    }
    
    if (check_battle_defeat()) {
      return 'l';
    }
    
    if (!is_last) {
      SPACE
      std::cout << "==================================\n";
      std::cout << "Continue (c) or Retreat (r)?\n";
      std::cout << "==================================\n";
      
      while (true) {
        char choice = State::cin();
        
        if (choice == 'c' || choice == 'C') {
          break;
        }
        else if (choice == 'r' || choice == 'R') {

          if (check_battle_defeat()) {
            GAME_MESSAGE("Cannot retreat - all dead!");
            return 'l';
          }
          GAME_MESSAGE("Retreating ...");
          return 'g';
        }
        else {
          GAME_MESSAGE("Press 'c' or 'r' !");
        }
      }
    }
  }
  
  if (!check_battle_defeat()) {
    GAME_MESSAGE("Dungeon cleared!");
    return 'w';
  } else {
    GAME_MESSAGE("Failed at the end!");
    return 'l';
  }
}