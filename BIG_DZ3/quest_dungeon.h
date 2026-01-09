#ifndef QUEST_DUNGEON_H_
#define QUEST_DUNGEON_H_

#include <vector>
#include <string>
#include "quest_config.h"
#include "room_generator.h"
#include "entitys.h"

struct Room;

/*                                                 класс подземелья для квестов
                                                   ├─ генерирует последовательность комнат
                                                   ├─ обрабатывает каждую комнату
                                                   ├─ предлагает отступление после комнаты
                                                   ❘
                                                   ├─ run() - основной цикл
                                                   └─ offer_retreat() - предложение отступить
*/
class QuestDungeon {
private:
  std::vector<Room> rooms;
  int current_room;
  QuestConfig config;
  int avg_level;
  
  //                                                 предложение отступить
  //                                                 ├─ показывает меню выбора
  //                                                 ├─ обрабатывает ввод игрока
  //                                                 └─ возвращает true если игрок отступает
  bool offer_retreat();
  
  //                                                 проверка поражения в бою
  //                                                 ├─ проверяет, есть ли живые герои
  //                                                 └─ возвращает true если все герои мертвы
  bool check_battle_defeat() const;
  
public:
  //                                                 конструктор подземелья
  //                                                 QuestType type - тип квеста
  //                                                 ├─ получает конфиг квеста
  //                                                 ├─ вычисляет средний уровень отряда
  //                                                 └─ готовит подземелье к запуску
  QuestDungeon(QuestType type);
  
  //                                                 основной цикл подземелья
  //                                                 ├─ генерирует комнаты
  //                                                 ├─ обрабатывает каждую комнату
  //                                                 └─ предлагает отступление
  //                                                     ├─ w - won
  //                                                     ├─ g - give up
  //                                                     └─ l - luse 
  char run();
};

#endif // QUEST_DUNGEON_H_