#include "batle.h"
#include <iostream>

//=================================================
//                                       переменные

std::random_device Batle_system::rd;
std::default_random_engine Batle_system::gen(rd());

//=================================================
//                                 calculate_damage

int Batle_system::calculate_damage(double base_damage, int armor, bool is_defending) const {
  double defense_multiplier = is_defending ? DEFENSE_MULTIPLIER : BASE_DEFENSE_MULTIPLIER;
  double effective_armor = armor * defense_multiplier;
  double damage_reduction = effective_armor * ARMOR_EFFECTIVENESS;
  double final_damage = base_damage - damage_reduction;
  
  if (final_damage < MINIMUM_DAMAGE) {
    final_damage = MINIMUM_DAMAGE;
  }
  
  return static_cast<int>(final_damage);
}

//=================================================
//                                       select_enemy_target

Enemy* Batle_system::select_enemy_target() const {
  std::vector<Enemy*> living_enemies;
  for (auto enemy : battle_enemies) {
    if (enemy->get_curent_hp() > 0) {
      living_enemies.push_back(enemy);
    }
  }
  if (living_enemies.empty()) return nullptr;
  
  std::uniform_int_distribution<> dist(0, living_enemies.size() - 1);
  return living_enemies[dist(gen)];
}

//=================================================
//                                  apply_ability_effects

void Batle_system::apply_ability_effects(Hero* hero, std::vector<double>& effects) {
  if (effects.empty()) {
    GAME_MESSAGE("Ability failed !");
    return;
  }
  
  const Ability& ability = hero->get_ability();
  GAME_MESSAGE(("Used " + ability.name + " !").c_str());
  
  if (effects.size() > DMG_MULT_BASE && effects[DMG_MULT_BASE] >= 1) { 
    double dmg_mult = effects[DMG_MULT_BASE];
    double target_count = 1.0;
    
    if (effects.size() > TARGET_COUNT && effects[TARGET_COUNT] >= 1) {
      target_count = effects[TARGET_COUNT];
    }
    
    std::vector<Enemy*> living_enemies;
    for (auto enemy : battle_enemies) {
      if (enemy->get_curent_hp() > 0) {
        living_enemies.push_back(enemy);
      }
    }
    
    if (!living_enemies.empty()) {
      int targets = std::min(static_cast<int>(target_count), 
                            static_cast<int>(living_enemies.size()));
      
      // Рассчитываем урон
      double base_damage = hero->get_damage();
      double ability_damage = base_damage * (dmg_mult / 100.0);
      
      for (int i = 0; i < targets; i++) {
        int final_damage = static_cast<int>(ability_damage);
        if (final_damage > 0) {
          living_enemies[i]->take_damage(final_damage);
          
          if (living_enemies[i]->get_curent_hp() <= 0) {
            GAME_MESSAGE("Enemy defeated !");
          }
        }
      }
    }
  }
  
  if (effects.size() > HEAL_BASE && effects[HEAL_BASE] >= 1) {
    double heal_amount = effects[HEAL_BASE];
    bool healed = false;
    
    for (auto ally : battle_heroes) {
      if (ally != hero && ally->get_curent_hp() > 0 && 
          ally->get_curent_hp() < ally->get_max_hp() && !healed) {
        
        int final_heal = static_cast<int>(heal_amount);
        ally->take_damage(-final_heal); // Отрицательный урон = лечение
        GAME_MESSAGE("Ally healed!");
        healed = true;
        break;
      }
    }
    
    if (!healed) {
      // 11: SELF_HEAL_BASE - самолечение
      if (effects.size() > SELF_HEAL_BASE && effects[SELF_HEAL_BASE] >= 1) {
        double self_heal = effects[SELF_HEAL_BASE];
        int final_self_heal = static_cast<int>(self_heal);
        hero->take_damage(-final_self_heal);
        GAME_MESSAGE("Self healed!");
      }
    }
  }
  
  if (effects.size() > DEFENSE_BONUS_BASE && effects[DEFENSE_BONUS_BASE] >= 1) {

    double protected_allies = 1.0;
    if (effects.size() > PROTECTED_ALLIES_BASE && effects[PROTECTED_ALLIES_BASE] >= 1) {
      protected_allies = effects[PROTECTED_ALLIES_BASE];
    }
    
    int count = 0;
    int max_protect = static_cast<int>(protected_allies);
    
    for (size_t i = 0; i < battle_heroes.size(); i++) {
      if (battle_heroes[i] != hero && 
          battle_heroes[i]->get_curent_hp() > 0 &&
          count < max_protect) {
        
        hero_defense_states[i] = true;
        count++;
      }
    }
    
    if (count > 0) {
      GAME_MESSAGE("Allies protected !");
    }
  }
  
  if (effects.size() > MANA_RESTORE_BASE && effects[MANA_RESTORE_BASE] >= 1) {
    GAME_MESSAGE("Mana restored!");
  }
}

//=================================================
//                                 check_battle_end

int Batle_system::check_battle_end() const {
  bool heroes_alive = false;
  for (auto hero : battle_heroes) {
    if (hero->get_curent_hp() > 0) {
      heroes_alive = true;
      break;
    }
  }
  
  bool enemies_alive = false;
  for (auto enemy : battle_enemies) {
    if (enemy->get_curent_hp() > 0) {
      enemies_alive = true;
      break;
    }
  }
  
  if (!enemies_alive) return 1;
  if (!heroes_alive) return -1;
  return 0;
}

//=================================================
//                             display_battle_state

void Batle_system::display_battle_state(int current_turn_index, bool is_hero_turn) const {
  SETUP_BASE_COLOR;
  SPACE;
  
  std::cout << "==================================\n";
  std::cout << "===          BATTLE            ===\n";
  std::cout << "==================================\n";
  
  int display_counter = 0;
  
  int arrow_position = -1;
  
  size_t max_participants = battle_heroes.size();
  if (battle_enemies.size() > max_participants) {
    max_participants = battle_enemies.size();
  }
  
  for (size_t i = 0; i < max_participants; i++) {
    if (i < battle_heroes.size() && battle_heroes[i]->get_curent_hp() > 0) {
      if (is_hero_turn && i == static_cast<size_t>(current_turn_index)) {
        arrow_position = display_counter;
      }
      display_counter++;
    }
    
    if (i < battle_enemies.size() && battle_enemies[i]->get_curent_hp() > 0) {
      if (!is_hero_turn && i == static_cast<size_t>(current_turn_index)) {
        arrow_position = display_counter;
      }
      display_counter++;
    }
  }
  
  display_counter = 0;
  
  for (size_t i = 0; i < max_participants; i++) {
    // Герой
    if (i < battle_heroes.size() && battle_heroes[i]->get_curent_hp() > 0) {
      if (display_counter == arrow_position) {
        std::cout << "▼\n";
      }
      
      if (hero_defense_states[i]) {
        std::cout << "∎ ";
      }
      battle_heroes[i]->print_short();
      display_counter++;
    }
    
    // Враг
    if (i < battle_enemies.size() && battle_enemies[i]->get_curent_hp() > 0) {
      if (display_counter == arrow_position) {
        std::cout << "▼\n";
      }
      
      battle_enemies[i]->print_short();
      display_counter++;
    }
  }
  
  std::cout << "==================================\n";
}

//=================================================
//                                display_turn_menu

void Batle_system::display_turn_menu(const std::string& hero_name) const {
  std::cout << "==================================\n";
  std::cout << "Attack           (a) =============\n";
  std::cout << "Use ability      (s) =============\n";
  std::cout << "Defend           (d) =============\n";
  std::cout << "==================================\n";
}

//=================================================
//                                        hero_turn

void Batle_system::hero_turn(int hero_index) {
  Hero* hero = battle_heroes[hero_index];
  if (hero->get_curent_hp() <= 0) return;
  
  bool turn_complete = false;
  while (!turn_complete) {
    display_battle_state(hero_index, true);
    display_turn_menu(hero->get_name());
    
    char choice = State::cin();
    
    switch (choice) {
      case 'a': {
        std::cout << "==================================\n";
        std::cout << "Select target:                   =\n";
        
        for (size_t i = 0; i < battle_enemies.size(); i++) {
          if (battle_enemies[i]->get_curent_hp() > 0) {
            std::string target_str = "[";
            target_str += std::to_string(i + 1);
            target_str += "] ";
            target_str += battle_enemies[i]->get_name();
            target_str += " ";
            
            size_t current_length = target_str.length();
            if (current_length < OUTPUT_WIDTH) {
              target_str.append(OUTPUT_WIDTH - current_length, '=');
            }
            
            std::cout << target_str << "\n";
          }
        }
        
        std::cout << "==================================\n";
        
        char target_char = State::cin();
        if (target_char < '1' || target_char > static_cast<char>('0' + MAX_TARGET_SELECTION)) {
          GAME_MESSAGE("Invalid target !");
          continue;
        }
        
        int target_index = target_char - '0' - 1;
        if (target_index < 0 || target_index >= static_cast<int>(battle_enemies.size()) ||
            battle_enemies[target_index]->get_curent_hp() <= 0) {
          GAME_MESSAGE("Invalid target !");
          continue;
        }
        
        Enemy* target = battle_enemies[target_index];
        int damage = calculate_damage(hero->get_damage(), target->get_armor(), false);
        
        target->take_damage(damage);
        
        GAME_MESSAGE("Hero attacked!");
        
        if (target->get_curent_hp() <= 0) {
          GAME_MESSAGE("Enemy defeated !");
        }
        
        turn_complete = true;
        break;
      }
      
      case 's': {
        if (!hero->can_use_ability()) {
          GAME_MESSAGE("Not enough mana!");
          continue;
        }
        
        std::vector<double> effects = hero->use_ability();
        apply_ability_effects(hero, effects);
        
        turn_complete = true;
        break;
      }
      
      case 'd': {
        //                                                 защита
        hero_defense_states[hero_index] = true;
        
        // Статичная надпись для защиты
        GAME_MESSAGE("Hero defended!");
        
        turn_complete = true;
        break;
      }
      
      default: {
        GAME_MESSAGE("Invalid choice !");
        continue;
      }
    }
  }
}

//=================================================
//                                       enemy_turn

void Batle_system::enemy_turn(int enemy_index) {
  Enemy* enemy = battle_enemies[enemy_index];
  if (enemy->get_curent_hp() <= 0) return;
  
  display_battle_state(enemy_index, false);
  
  std::vector<Hero*> living_heroes;
  std::vector<size_t> hero_indices;
  for (size_t i = 0; i < battle_heroes.size(); i++) {
    if (battle_heroes[i]->get_curent_hp() > 0) {
      living_heroes.push_back(battle_heroes[i]);
      hero_indices.push_back(i);
    }
  }
  
  if (living_heroes.empty()) return;
  
  std::uniform_int_distribution<> dist(0, living_heroes.size() - 1);
  int random_index = dist(gen);
  Hero* target = living_heroes[random_index];
  size_t hero_index = hero_indices[random_index];
  
  bool is_defending = hero_index < hero_defense_states.size() && 
                     hero_defense_states[hero_index];
  
  int damage = calculate_damage(enemy->get_damage(), target->get_armor(), is_defending);
  
  target->take_damage(damage);
  

  GAME_MESSAGE("Enemy attacked !");
  
  if (target->get_curent_hp() <= 0) {
    GAME_MESSAGE("Hero has fallen!");
  }
}

//=================================================
//                           get_next_turn_entities

std::pair<int, bool> Batle_system::get_next_turn_entities(int current_index, bool is_hero_turn) {
  std::vector<std::pair<int, bool>> turn_order;
  
  size_t max_participants = battle_heroes.size();
  if (battle_enemies.size() > max_participants) {
    max_participants = battle_enemies.size();
  }
  
  for (size_t i = 0; i < max_participants; i++) {
    if (i < battle_heroes.size() && battle_heroes[i]->get_curent_hp() > 0) {
      turn_order.push_back(std::make_pair(i, true));
    }
    if (i < battle_enemies.size() && battle_enemies[i]->get_curent_hp() > 0) {
      turn_order.push_back(std::make_pair(i, false));
    }
  }
  
  if (turn_order.empty()) return std::make_pair(-1, false);
  
  if (current_index == -1) {
    return turn_order[0];
  }
  
  int order_index = -1;
  for (size_t i = 0; i < turn_order.size(); i++) {
    if (turn_order[i].first == current_index && turn_order[i].second == is_hero_turn) {
      order_index = i;
      break;
    }
  }
  
  if (order_index == -1) {
    return turn_order[0];
  }
  
  int next_order_index = (order_index + 1) % turn_order.size();
  return turn_order[next_order_index];
}

//=================================================
//                                              run

void Batle_system::run(std::vector<Enemy*> enemies) {
  battle_heroes.clear();
  battle_enemies = enemies;
  hero_defense_states.clear();
  
  for (int i = 1; i <= SQUAD_SIZE; i++) {
    Hero* hero = PLAYER.get_squad(i);
    if (hero != nullptr) {
      battle_heroes.push_back(hero);
      hero_defense_states.push_back(false);
    }
  }
  
  if (battle_heroes.empty()) {
    GAME_MESSAGE("No heroes in squad !");
    return;
  }
  
  int battle_result = 0;
  int current_index = -1;
  bool is_hero_turn = true;
  int round_count = 0;
  
  while (battle_result == 0) {
    round_count++;
    
    auto next_turn = get_next_turn_entities(current_index, is_hero_turn);
    current_index = next_turn.first;
    is_hero_turn = next_turn.second;
    
    if (current_index == -1) {
      break;
    }
    
    if (round_count > 1 && current_index == 0 && is_hero_turn) {
      for (size_t i = 0; i < hero_defense_states.size(); i++) {
        hero_defense_states[i] = false;
      }
    }
    
    if (is_hero_turn) {
      hero_turn(current_index);
    } else {
      enemy_turn(current_index);
    }
    
    battle_result = check_battle_end();
  }
  
  SPACE;
  if (battle_result == 1) {
    SETUP_BASE_COLOR;
    std::cout << "==================================\n";
    std::cout << "===        VICTORY!            ===\n";
    std::cout << "==================================\n";
    
  } else if (battle_result == -1) {
    SAD;
    std::cout << "==================================\n";
    std::cout << "===         DEFEAT             ===\n";
    std::cout << "==================================\n";
    
    GAME_MESSAGE("All heroes fallen!");
  }
  
  std::string sleep_cmd = "sleep ";
  sleep_cmd += std::to_string(VICTORY_DELAY);
  system(sleep_cmd.c_str());
  SPACE;
}

//=================================================
//                                            batle

void batle(std::vector<Enemy*> initial_enemies) {
  Batle_system battle;
  battle.run(initial_enemies);
}