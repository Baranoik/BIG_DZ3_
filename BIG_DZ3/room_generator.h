#ifndef ROOM_GENERATOR_H_
#define ROOM_GENERATOR_H_

#include <vector>
#include <string>
#include "constans.h"
#include "entitys.h"
#include "room_config.h"
#include"batle.h"

/*                                                 структура сгенерированной комнаты
                                                   ├─ description      :: текстовое описание
                                                   ├─ gold_reward      :: награда золотом
                                                   ├─ enemies          :: список врагов (EnemyType)
                                                   ├─ total_difficulty :: суммарная сложность
                                                   ├─ has_enemies      :: флаг наличия врагов
                                                   ❘
                                                   └─ has_treasure     :: флаг сокровища
*/
struct Room {
    std::string description;
    int gold_reward;
    std::vector<EnemyType> enemies;
    double total_difficulty;
    bool has_enemies;
    bool has_treasure;
};

/*                                                 генератор комнат для подземелий
                                                   ├─ статические методы
                                                   ├─ работает через RoomConfigs
                                                   ├─ генерирует врагов по сложности
                                                   ❘
                                                   ├─ generate_room()           :: основная генерация
                                                   ├─ generate_random_room()    :: случайный тип
                                                   ├─ generate_battle_room()    :: боевая комната
                                                   ├─ generate_treasure_room()  :: сокровищница
                                                   └─ generate_empty_room()     :: пустая комната
*/
class RoomGenerator {
private:
  static RoomConfigs room_configs;

/*                                                 generate_enemies()
                                                   ├─ алгоритм генерации врагов
                                                   ├─ учитывает средний уровень отряда
                                                   ├─ ограничивает сложность
                                                   ❘
                                                   ├─ генерит врагов
                                                   ├─ определяет лимит сложности
                                                   └─ гарант мин 1 враг
*/  
  static std::vector<EnemyType> generate_enemies(int avg_level);
    
public:


//                                                 генерирует одну комнату
  static Room generate_room(int room_type, int avg_level);
  
/*                                                 generate_random_room()
                                                   ├─ генерация случайной комнаты
                                                   ├─ работает по системе шансов
                                                   ├─ учитывает вероятности из констант
                                                   ❘
                                                   ├─ 1. генерирует число 1-100
                                                   ├─ 2. проверяет сокровищницу (первые TREASURE_ROOM_CANSE%)
                                                   ├─ 3. проверяет боевую (следующие BATTLE_ROOM_CANSE%)
                                                   └─ 4. остальное - пустая комната
*/
  static Room generate_random_room(int avg_level);
  
//                                                 генерирует боевую комнату
  static Room generate_battle_room(int avg_level);
  
//                                                 генерирует сокровищницу
  static Room generate_treasure_room(int avg_level);
  
//                                                 генерирует пустую комнату
  static Room generate_empty_room(int avg_level);
};

#endif // ROOM_GENERATOR_H_