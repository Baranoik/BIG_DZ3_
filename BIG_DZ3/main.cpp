#include "constans.h"
#include "entitys.h"
#include "console_body.h"
#include "self_stat.h"
#include "batle.h"
#include "room_config.h"
#include "room_generator.h"
#include <iostream>
#include <vector>


//=================================================
//                                           демо боя
/*
void demo_battle() {
  SETUP_BASE_COLOR;
  
  std::cout << "\n==================================\n";
  std::cout << "===   BATTLE DEMONSTRATION    ===\n";
  std::cout << "==================================\n\n";
  
  // Создаем тестовых врагов
  std::vector<Enemy*> enemies;
  enemies.push_back(new Enemy(RAT));
  enemies.push_back(new Enemy(WOLF));
  
  std::cout << "Press Enter to start battle demonstration...";
  std::cin.ignore();
  
  // Запускаем бой
  batle(enemies);
  
  // Очистка
  for (auto enemy : enemies) {
    delete enemy;
  }
}
*/
//=================================================
//                                           основная программа
