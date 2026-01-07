#ifndef ENTITY_CONFIG_H_
#define ENTITY_CONFIG_H_

//                                                 структура для хранения базовых значений
struct BaseStats {
  int base_hp;           
  int base_mana;         
  int base_armor;        
  double base_damage;  
};

//                                                 структура для хранения приростов
struct GrowthStats {
  int growth_hp;         
  int growth_mana;       
  int growth_armor;      
  double growth_damage; 
};

#endif // ENTITY_CONFIG_H_