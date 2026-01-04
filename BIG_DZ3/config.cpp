#include"constans.h"
#include"config.h"



RoleConfigs::RoleConfigs() {
//                                                 WARIOR
  configs.push_back({
    {WARIOR_BASE_HP, WARIOR_BASE_MANA, WARIOR_BASE_ARMOR, WARIOR_DMG_MULTYPLAER},
    {WARIOR_HPBAR_MULTYPLAER, WARIOR_MANA_MULTYPLAER, WARIOR_ARMOR_MULTYPLAER, WARIOR_DMG_MULTYPLAER}
  });
    
//                                                 WARLOK
  configs.push_back({
    {WARLOK_BASE_HP, WARLOK_BASE_MANA, WARLOK_BASE_ARMOR, WARLOK_DMG_MULTYPLAER},
    {WARLOK_HPBAR_MULTYPLAER, WARLOK_MANA_MULTYPLAER, WARLOK_ARMOR_MULTYPLAER, WARLOK_DMG_MULTYPLAER}
  });

//                                                 RANGER
  configs.push_back({
    {RANGER_BASE_HP, RANGER_BASE_MANA, RANGER_BASE_ARMOR, RANGER_DMG_MULTYPLAER},
    {RANGER_HPBAR_MULTYPLAER, RANGER_MANA_MULTYPLAER, RANGER_ARMOR_MULTYPLAER, RANGER_DMG_MULTYPLAER}
  });
    
//                                                 CLERIK
  configs.push_back({
    {CLERIK_BASE_HP, CLERIK_BASE_MANA, CLERIK_BASE_ARMOR, CLERIK_DMG_MULTYPLAER},
    {CLERIK_HPBAR_MULTYPLAER, CLERIK_MANA_MULTYPLAER, CLERIK_ARMOR_MULTYPLAER, CLERIK_DMG_MULTYPLAER}
  });
};


const RoleStats& RoleConfigs::getStats(int roleIndex) const {
  return configs[roleIndex];
};

int RoleConfigs::getRoleCount() const {
  return configs.size();
};
