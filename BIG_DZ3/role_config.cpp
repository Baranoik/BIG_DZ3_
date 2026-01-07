#include "constans.h"
#include "role_config.h"


RoleConfigs::RoleConfigs() {
    // Инициализируем вектор для всех ролей с 13 параметрами
    std::vector<double> default_params(13, 0.0);
    
    // WARIOR
    std::vector<double> warrior_params = default_params;
    warrior_params[PROTECTED_ALLIES_BASE] = 1.0;
    warrior_params[PROTECTED_ALLIES_GROWTH] = 0.5;
    warrior_params[DEFENSE_BONUS_BASE] = 50.0;
    warrior_params[DEFENSE_BONUS_GROWTH] = 5.0;
    
    configs.push_back({
        {WARIOR_BASE_HP, WARIOR_BASE_MANA, WARIOR_BASE_ARMOR, WARIOR_BASE_DMG},
        {WARIOR_HPBAR_MULTYPLAER, WARIOR_MANA_MULTYPLAER, WARIOR_ARMOR_MULTYPLAER, WARIOR_DMG_MULTYPLAER},
        {"Cover", 
         "Protects allies by increasing their defense",
         10, 2,
         "Protects allies and increases their defense",
         warrior_params
        }
    });
    
    // WARLOK
    std::vector<double> warlock_params = default_params;
    warlock_params[DMG_MULT_BASE] = 150.0;
    warlock_params[DMG_MULT_GROWTH] = 10.0;
    warlock_params[TARGET_COUNT] = 2.0;
    
    configs.push_back({
        {WARLOK_BASE_HP, WARLOK_BASE_MANA, WARLOK_BASE_ARMOR, WARLOK_BASE_DMG},
        {WARLOK_HPBAR_MULTYPLAER, WARLOK_MANA_MULTYPLAER, WARLOK_ARMOR_MULTYPLAER, WARLOK_DMG_MULTYPLAER},
        {"Fireball", 
         "Attacks enemies with magical fire",
         15, 3,
         "Deals damage to multiple enemies",
         warlock_params
        }
    });

    // RANGER
    std::vector<double> ranger_params = default_params;
    ranger_params[DMG_MULT_BASE] = 120.0;
    ranger_params[DMG_MULT_GROWTH] = 8.0;
    ranger_params[MANA_RESTORE_BASE] = 10.0;
    ranger_params[MANA_RESTORE_GROWTH] = 3.0;
    
    configs.push_back({
        {RANGER_BASE_HP, RANGER_BASE_MANA, RANGER_BASE_ARMOR, RANGER_BASE_DMG},
        {RANGER_HPBAR_MULTYPLAER, RANGER_MANA_MULTYPLAER, RANGER_ARMOR_MULTYPLAER, RANGER_DMG_MULTYPLAER},
        {"Viper Shot", 
         "Precise shot that restores mana to an ally",
         12, 2,
         "Deals damage to one enemy and restores mana to an ally",
         ranger_params
        }
    });
    
    // CLERIK
    std::vector<double> cleric_params = default_params;
    cleric_params[HEAL_BASE] = 30.0;
    cleric_params[HEAL_GROWTH] = 8.0;
    cleric_params[SELF_HEAL_BASE] = 15.0;
    cleric_params[SELF_HEAL_GROWTH] = 4.0;
    
    configs.push_back({
        {CLERIK_BASE_HP, CLERIK_BASE_MANA, CLERIK_BASE_ARMOR, CLERIK_BASE_DMG},
        {CLERIK_HPBAR_MULTYPLAER, CLERIK_MANA_MULTYPLAER, CLERIK_ARMOR_MULTYPLAER, CLERIK_DMG_MULTYPLAER},
        {"Healing", 
         "Heals wounded allies",
         20, 3,
         "Heals an ally or self",
         cleric_params
        }
    });
};

const RoleStats& RoleConfigs::getStats(int roleIndex) const {
    return configs[roleIndex];
};

int RoleConfigs::getRoleCount() const {
    return configs.size();
};