#include "quest_dungeon.h"
#include "batle.h"
#include "console_body.h"
#include <iostream>
#include <random>

QuestDungeon::QuestDungeon(QuestType type) {
    QuestConfigs configs;
    config = configs.get_config(static_cast<int>(type));
    
    avg_level = BASE.get_avglv();
    
    current_room = 0;
    rooms.clear();
}

bool QuestDungeon::offer_retreat() {
    SETUP_BASE_COLOR;
    std::cout << "\n==================================\n";
    std::cout << "Continue or retreat?             =\n";
    std::cout << "==================================\n";
    std::cout << "Continue (c)                     =\n";
    std::cout << "Retreat (r) - get partial reward =\n";
    std::cout << "==================================\n";
    
    char choice = State::cin();
    
    if (choice == 'r' || choice == 'R') {
        GAME_MESSAGE("Retreating from dungeon...");
        return true;
    }
    
    return false;
}

bool QuestDungeon::check_battle_defeat() const {
    for (int i = 1; i <= SQUAD_SIZE; i++) {
        Hero* hero = PLAYER.get_squad(i);
        if (hero != nullptr && hero->get_curent_hp() > 0) {
            return false;
        }
    }
    return true;
}

std::string QuestDungeon::run() {
    for (int i = 0; i < config.room_count; i++) {
        if (config.is_final_boss && i == config.room_count - 1) {
            Room boss_room = RoomGenerator::generate_room(BOSS_ROOM, avg_level);
            rooms.push_back(boss_room);
        } else {
            Room room = RoomGenerator::generate_random_room(avg_level);
            rooms.push_back(room);
        }
    }
    
    for (current_room = 0; current_room < rooms.size(); current_room++) {
        Room& room = rooms[current_room];
        
        
        if (check_battle_defeat()) {
            GAME_MESSAGE("All heroes have fallen !");
            return "поражение";
        }
        
        if (current_room < rooms.size() - 1) {
            if (offer_retreat()) {
                return "отступил";
            }
        }
    }
    
    // Все комнаты пройдены
    GAME_MESSAGE("Dungeon cleared!");
    return "победа";
}