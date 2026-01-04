#ifndef CONFIG_H_
#define CONFIG_H_

#include <vector>

//                                                 струткура для хранения базвых значений
struct BaseStats {
  int armor;
  int hp_multiplier;
  int mana_multiplier;
  double damage_multiplier;
};

//                                                 струткура для хранения приростов
struct GrowthStats {
  int armor_growth;
  int hp_growth;
  int mana_growth;
  double damage_growth;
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

#endif // CONFIG_H_