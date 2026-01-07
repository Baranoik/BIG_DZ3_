#include "constans.h"
#include "entitys.h"
#include "console_body.h"
#include "self_stat.h"
#include "batle.h"
#include <iostream>
#include <vector>


//=================================================
//                                           демо боя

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

//=================================================
//                                           основная программа

int main() {
  
  // Инициализация игрока
  PLAYER.get_player();
  
  // Создаем пару тестовых героев
  Hero* hero1 = new Hero();
  Hero* hero2 = new Hero();
  Hero* hero3 = new Hero();
  hero2->lv_up(0);
    hero2->lv_up(0);
      hero2->lv_up(0);
        hero2->lv_up(0);
          hero2->lv_up(0);
            hero2->lv_up(0);
              hero2->lv_up(0);  
              hero2->lv_up(0);
    hero2->lv_up(0);
      hero2->lv_up(0);
        hero2->lv_up(0);
          hero2->lv_up(0);
            hero2->lv_up(0);
              hero2->lv_up(0);

  PLAYER.set(hero1);
  PLAYER.set(hero2);
  
  // Запускаем стартовый экран
  demo_battle();
  State::menu();
  return 0;
}