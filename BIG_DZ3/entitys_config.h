#ifndef ENTITY_CONFIG_H_
#define ENTITY_CONFIG_H_

#include"constans.h"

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

struct Ability {
    std::string name;
    std::string description;
    int base_mana_cost;
    int mana_cost_per_level;
    std::string effect_formula;
    
    // Вектор параметров для вычисления эффекта
    // Унифицированный формат для всех ролей:
    // [0] - damage_multiplier_base (% базового урона)
    // [1] - damage_multiplier_growth (% роста за уровень)
    // [2] - heal_amount_base (базовое лечение)
    // [3] - heal_amount_growth (рост лечения за уровень)
    // [4] - mana_restore_base (базовая восстанавливаемая мана)
    // [5] - mana_restore_growth (рост восстановления маны за уровень)
    // [6] - defense_bonus_base (% базовой защиты)
    // [7] - defense_bonus_growth (% роста защиты за уровень)
    // [8] - target_count (количество целей, 0 для одиночной)
    // [9] - protected_allies_base (базовое количество защищаемых союзников)
    // [10] - protected_allies_growth (рост защищаемых союзников за уровень)
    // [11] - self_heal_base (базовое самолечение)
    // [12] - self_heal_growth (рост самолечения за уровень)
    std::vector<double> ability_params;
    
    
    // Метод для безопасного доступа к параметрам
    double get_param(int index, double default_value = 0.0) const {
        if (index >= 0 && index < static_cast<int>(ability_params.size())) {
            return ability_params[index];
        }
        return default_value;
    }
};
#endif // ENTITY_CONFIG_H_