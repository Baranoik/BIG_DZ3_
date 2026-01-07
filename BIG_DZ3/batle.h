#ifndef BATLE_H_
#define BATLE_H_

#include "constans.h"
#include "output_config.h"
#include "entitys.h"
#include "console_body.h"
#include <vector>
#include <random>

//                                                 класс для боя
//                                                 ├─ содержит все необходимые векторы и методы для битвы
//                                                 ❘
//                                                 ├─ battle_heroes             :: герои в бою
//                                                 ├─ battle_enemies            :: враги в бою
//                                                 ├─ hero_defense_states       :: состояния защиты
//                                                 ❘
//                                                 ├─ hero_turn()
//                                                 ├─ enemy_turn()
//                                                 ├─ check_battle_end() 
//                                                 ├─ display_battle_state()    :: отображение состояния боя
//                                                 ├─ display_turn_menu()       :: меню действий
//                                                 ├─ select_enemy_target()     :: выбор цели
//                                                 ├─ apply_ability_effects()   :: применение способностей
//                                                 ├─ calculate_damage()        :: расчет урона
//                                                 ├─ get_next_turn_entities()  :: определение очереди хода
//                                                 ❘
//                                                 └─ run()                     :: основной цикл боя
class Batle_system {

private:

  std::vector<Hero*> battle_heroes;
  std::vector<Enemy*> battle_enemies;
  std::vector<bool> hero_defense_states;
  
  static std::random_device rd;
  static std::default_random_engine gen;
  
//                                                 ход героя
//                                                 ├─ проверка жив ли герой
//                                                 ├─ отображение состояния
//                                                 ├─ меню действий
//                                                 ❘
//                                                 ├─ 'a' - атака             :: [calculate_damage()]
//                                                 ├─ 's' - способность       :: [apply_ability_effects()]
//                                                 └─ 'd' - защита            :: [hero_defense_states = true]
  void hero_turn(int hero_index);

//                                                 ход врага
//                                                 ├─ проверка жив ли враг
//                                                 ├─ выбор случайной живой цели
//                                                 ├─ расчет урона с учетом защиты
//                                                 └─ атака героя
  void enemy_turn(int enemy_index);

//                                                 проверка окончания боя
//                                                 ├─ проверка живых героев
//                                                 ├─ проверка живых врагов
//                                                 ❘
//                                                 ├─ 1  - победа (нет живых врагов)
//                                                 ├─ -1 - поражение (нет живых героев)
//                                                 └─ 0  - продолжается
  int check_battle_end() const;

//                                                 отображение текущего состояния боя
//                                                 current_turn_index - индекс текущего ходящего
//                                                 is_hero_turn - true если ходит герой, false если враг
//                                                 ├─ заголовок боя 
//                                                 ├─ список участников       ::[entitys.h : print_short()]
//                                                 ├─ (▼) - ходящий
//                                                 └─ (∎) - защита 
  void display_battle_state(int current_turn_index, bool is_hero_turn) const;

//                                                 отображение меню действий для героя
//                                                 const std::string& hero_name - имя текущего героя
//                                                 ├─ 'a' - атака             :: [calculate_damage()]
//                                                 ├─ 's' - способность       :: [apply_ability_effects()]
//                                                 └─ 'd' - защита            :: [hero_defense_states = true]
  void display_turn_menu(const std::string& hero_name) const;

//                                                 выбор цели для атаки
//                                                 ├─ создает список живых врагов
//                                                 ├─ выбирает случайную цель
//                                                 └─ возвращает указатель на врага или nullptr
  Enemy* select_enemy_target() const;

//                                                 применение эффектов способности
//                                                 Hero* hero - герой использующий способность
//                                                 std::vector<double>& effects - параметры эффектов
//                                                 ├─ проверка доступности        ::[Hero::can_use_ability()]
//                                                 ├─ расчет маны                 ::[Hero::calculate_ability_mana_cost()]
//                                                 ├─ применение урона            ::[DMG_MULT_BASE]
//                                                 ├─ лечение союзников           ::[HEAL_BASE]
//                                                 ├─ восстановление маны         ::[MANA_RESTORE_BASE]
//                                                 ├─ бонус защиты                ::[DEFENSE_BONUS_BASE]
//                                                 ├─ защита союзников            ::[PROTECTED_ALLIES_BASE]
//                                                 └─ самолечение                 ::[SELF_HEAL_BASE]
  void apply_ability_effects(Hero* hero, std::vector<double>& effects);

//                                                 расчет урона с учетом брони и защиты
//                                                 double base_damage - базовый урон
//                                                 int armor - броня цели
//                                                 bool is_defending - флаг защиты цели
//                                                 ├─ DEFENSE_MULTIPLIER - множитель защиты (constans.h)
//                                                 ├─ ARMOR_EFFECTIVENESS - эффективность брони (constans.h)
//                                                 └─ MINIMUM_DAMAGE - минимальный урон (constans.h)
  int calculate_damage(double base_damage, int armor, bool is_defending) const;

//                                                 получение следующего участника для хода
//                                                 int current_index - текущий индекс
//                                                 bool is_hero_turn - тип текущего ходящего
//                                                 ├─ создает очередь хода (герои → враги)
//                                                 ├─ учитывает только живых участников
//                                                 ├─ циклический переход к следующему
//                                                 └─ возвращает пару: {индекс, is_hero}
  std::pair<int, bool> get_next_turn_entities(int current_index, bool is_hero_turn);

public:

//                                                 бойм
//                                                 std::vector<Enemy*> enemies - вектор в бою
//                                                 ├─ enemies и squad 
//                                                 ├─ проверка наличия героев
//                                                 ├─ основной цикл боя
//                                                 ├─ обработка очереди ходов
//                                                 ├─ сброс защиты в начале раунда
//                                                 ├─ проверка окончания [check_battle_end()]
//                                                 └─ вывод результата (победа/поражение)
  void run(std::vector<Enemy*> enemies);

};

//                                                 основная функция для запуска боя
//                                                 std::vector<Enemy*> initial_enemies - начальные враги
//                                                 ├─ создает объект  Batle_system
//                                                 └─ запускает бой  [Batle_system::run()]
void batle(std::vector<Enemy*> initial_enemies);

#endif // BATLE_H_