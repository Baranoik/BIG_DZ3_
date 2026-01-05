#ifndef CONFIG_H_
#define CONFIG_H_

#include <vector>

//                                                 структура для хранения базовых значений
struct BaseStats {
  int base_role_hp;           
  int base_role_mana;         
  int base_role_armor;        
  double base_role_damage;  
};

//                                                 структура для хранения приростов
struct GrowthStats {
  int growth_role_hp;         
  int growth_role_mana;       
  int growth_role_armor;      
  double growth_role_damage; 
};

//                                                 струткура для хранения всех статов роли
struct RoleStats {
  BaseStats base;
  GrowthStats growth;
};

//                                                 роли
//                                                 при измении внасить роль в список ролей!!!
//                                                 !! думаю добавить сюда спец абилки в будующем
class RoleConfigs {
private:
  std::vector<RoleStats> configs;
  
public:
//                                                 конструктор для удобного добавления новых ролей
  RoleConfigs();
//                                                 способ взаимодействия 
//                                                 const - тогочтобы случайно не повредить
  const RoleStats& getStats(int roleIndex) const;
  int getRoleCount() const;
};

//                                                 список всех ролей
//                                                 !!! задумка использовать это как аргумант функции действий в боевке
enum ROLE{
/*                                                 Воин

                                                   "Прикрытие"
                                                   Защищает 1 + (уровень / 2) случайных союзников.
                                                   Союзники переходят в статус, аналогичный действию “Защищаться”.
                                                   Бонус защиты: +50% + (5% * уровень)
                                                   Стоимость: 10 + (2 * уровень) MP*/  
  WARIOR = 0,
/*                                                 Маг

                                                   "Огненный шар"
                                                   Урон: (150% + 10% * уровень) от атаки двум случайным врагам
                                                   Стоимость: 15 + (3 * уровень) MP*/  
  WARLOK = 1,
/*                                                 Лучник

                                                   "Выстрел Гадюки"
                                                   Урон: (120% + 8% * уровень) атаки выбранному врагу
                                                   Восстанавливает 10 + (3 * уровень) MP случайному союзнику
                                                   Стоимость: 12 + (2 * уровень) MP*/
  RANGER = 2,
/*                                                 Жрец

                                                   "Лечение"
                                                   Восстанавливает 30 + (8 * уровень) HP случайному раненому союзнику
                                                   Если все здоровы: 15 + (4 * уровень) HP себе
                                                   Стоимость: 20 + (3 * уровень) MP*/
  CLERIK = 3,
};

#endif // CONFIG_H_