#ifndef CONSOLE_BODY_H_
#define CONSOLE_BODY_H_


#include<iostream>
#include<vector>
#include<cstdio>
#include"constans.h"
#include"entitys.h"
#include"self_stat.h"
#include"output_config.h"
#include "quest_config.h"
#include "quest_dungeon.h"

extern bool Stroge_flag;

//                                                 Группа функций консоли
//                                                 ├─ cin() - кастомный
//                                                 ❘
//                                                 ├─ start_skin()
//                                                 ├─ shop()
//                                                 ├─ qest selection()
//                                                 └─ menu()
namespace State{

//                                                 считывает один символ без enter
//                                                 можно использовать как ожидание
//                                                 сделал кастомным потомучто другие способы оч грамоские
  char cin();

//                                                 обложка
  void start_skrin();

//                                                 магазин 
//                                                 bool Stroge_flag
//                                                 ├─ 1 - при запуске создаст новый список
//                                                 └─ 0 - быдет работать со старым
//                                                 <Hero*> shop_heroes - список героев в асортименте
//                                                 ├─ покупка героев
//                                                 ├─ обновление списка
//                                                 ├─ проверки
//                                                 ├─ подробный просмотр
//                                                 └─ работа с вводом
//                                                     ├─ 'b' + номер              :: покупка героя [self_stat.h : set(номер)]
//                                                     ├─ 's'                      :: обновление ассортимента [Stroge_flag = 1]
//                                                     ├─ 'i' + номер              :: подробный просмотр героя [Hero::print(1)]
//                                                     └─ '░'                      :: возврат в меню [State::menu()]
  void shop();

//                                                 выбор квесто сложный и простой
/*
                                                  !!сделать счетчик квестов
                                                  !!
*/

  void quest_selection();

//                                                 просмотр отряда
//                                                 int counter - количество героев в отряде
//                                                 ├─ отображение золота
//                                                 ├─ отображение отряда
//                                                 ├─ лечение героев
//                                                 ├─ перемещение героев
//                                                 ├─ увольнение героев
//                                                 ├─ детальный просмотр
//                                                 └─ работа с вводом
//                                                     ├─ 'h' + номер              :: лечение героя [Hero::pure_heal()]
//                                                     ├─ 'r' + номер + номер      :: перемещение героя [self_stat.h : replace()]
//                                                     ├─ 'f' + номер              :: увольнение героя [self_stat.h : remove()]
//                                                     ├─ 'i' + номер              :: детальный просмотр [Hero::print(1)]
//                                                     └─ '░'                      :: возврат в меню [State::menu()]
  void self_review();
  void self_review();

//                                                 меню
//                                                 ├─ shop()
//                                                 ├─ quest_selection()
//                                                 └─ self_review()
//                                                 если вводить неправильно будет злится и краснеть)
  void menu();



  //                                                 новые методы для системы квестов
  //                                                 start_quest - запуск выбранного квеста
  void start_quest(QuestType type);
  
  //                                                 process_quest_reward - обработка награды после квеста
  void process_quest_reward(QuestType type, std::string result);
  
  //                                                 check_game_over - проверка условий поражения
  bool check_game_over();
  
  //                                                 final_victory - экран финальной победы
  void final_victory();
  
  //                                                 update_shop_after_quest - обновление магазина
  void update_shop_after_quest();
  
  //                                                 check_victory - проверка победы (босс убит)
  bool check_victory();  

  void game_over_screen();
};



#endif //CONSOLE_BODY_H_ 