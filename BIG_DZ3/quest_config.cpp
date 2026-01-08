#include "quest_config.h"
#include "constans.h"
#include"room_config.h"
#include"room_generator.h"
#include <iostream>

// Инициализация статической переменной
int QuestConfigs::quests_completed = 0;

QuestConfigs::QuestConfigs() {
// Базовые квесты
//(я правда думал что успею сделать сайд квесты ▛ ^ ▜ )
    configs.push_back({
        "Goblin Caves",
        "Simple goblin infestation",
        2,  // комнаты
        200, // полная награда
        50,  // 50% при отступлении
        1.0, // множитель сложности
        false, // не босс
        true,  // всегда доступен
        0      // требование: 0 пройденных квестов
    });
    
    configs.push_back({
        "Magic Forest",
        "Mysterious enchanted woods", 
        3, 350, 50, 1.5, false, true, 0
    });
    
    configs.push_back({
        "Undead Castle",
        "Haunted castle of the undead",
        4, 500, 50, 2.0, false, false, 1
    });
    
    configs.push_back({
        "Dark Temple",
        "Ancient temple of dark rituals",
        4, 650, 50, 2.5, false, false, 2 
    });
    
    configs.push_back({
        "Dragon's Lair",
        "Final battle with the dragon",
        5, 1000, 50, 3.0, true, false, 3 
    });
}

const QuestConfig& QuestConfigs::get_config(int quest_type) const {
    if (quest_type >= 0 && quest_type < static_cast<int>(configs.size())) {
        return configs[quest_type];
    }
    
    static QuestConfig default_config = {
        "Unknown Quest", "Error", 1, 0, 0, 1.0, false, false, 0
    };
    return default_config;
}

bool QuestConfigs::is_quest_available(int quest_type) const {
    if (quest_type < 0 || quest_type >= static_cast<int>(configs.size())) {
        return false;
    }
    
    const QuestConfig& config = configs[quest_type];
    
    return config.is_available && 
           (quests_completed >= config.unlock_requirement);
}