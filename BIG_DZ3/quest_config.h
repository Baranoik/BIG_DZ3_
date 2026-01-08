#ifndef QUEST_CONFIG_H_
#define QUEST_CONFIG_H_

#include <vector>
#include <string>

/*                                                 структура конфигурации квеста
//                                                 ├─ name              :: название квеста
//                                                 ├─ description       :: описание
//                                                 ├─ room_count        :: количество комнат (2-5)
//                                                 ├─ full_gold_reward  :: полная награда
//                                                 ├─ partial_gold_mult :: процент награды при отступлении
//                                                 ├─ difficulty_mult   :: множитель сложности врагов
//                                                 ├─ is_final_boss     :: финальный босс?
//                                                 ├─ is_available      :: базово доступен?
//                                                 └─ unlock_requirement :: требование для разблокировки
*/
struct QuestConfig {
    std::string name;
    std::string description;
    int room_count;
    int full_gold_reward;
    int partial_gold_mult;
    double difficulty_mult;
    bool is_final_boss;
    bool is_available;
    int unlock_requirement;
};

/*                                                 конфигуратор квестов
//                                                 ├─ хранит конфиги всех типов квестов
//                                                 ├─ управляет прогрессом разблокировки
//                                                 ├─ предоставляет доступ к конфигам
//                                                 └─ отслеживает пройденные квесты
*/
class QuestConfigs {
private:
    std::vector<QuestConfig> configs;
    static int quests_completed;
    
public:
    QuestConfigs();
    
    const QuestConfig& get_config(int quest_type) const;
    int get_quest_count() const { return configs.size(); }
    
//                                                 проверка доступности квеста
//                                                 quest_type - тип квеста
//                                                 ├─ проверяет is_available в конфиге
//                                                 ├─ сравнивает с unlock_requirement
//                                                 └─ возвращает true если квест доступен
    bool is_quest_available(int quest_type) const;
    
//                                                 отметить квест как пройденный
//                                                 ├─ увеличивает счетчик quests_completed
//                                                 ├─ позволяет разблокировать новые квесты
//                                                 └─ вызывается после успешного прохождения
    static void mark_quest_completed() { quests_completed++; }
    
    static int get_completed_count() { return quests_completed; }
    static void reset_progress() { quests_completed = 0; }
};

/*                                                 список типов квестов
//                                                 ├─ базовые квесты для кампании
//                                                 ├─ финальный босс в конце
//                                                 └─ заготовки для расширения (аркадный режим и т.д.)
*/
enum QuestType {
    GOBLIN_CAVES = 0,   // 2 комнаты, 200 золота
    MAGIC_FOREST = 1,   // 3 комнаты, 350 золота
    UNDEAD_CASTLE = 2,  // 4 комнаты, 500 золота
    DARK_TEMPLE = 3,    // 4 комнаты, 650 золота
    DRAGON_LAIR = 4,    // 5 комнат, 1000 золота + босс
};

#endif // QUEST_CONFIG_H_