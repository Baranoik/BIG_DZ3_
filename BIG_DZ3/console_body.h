#ifndef CONSOLE_BODY_H_
#define CONSOLE_BODY_H_


#include<iostream>
#include<vector>
#include<cstdio>
#include"constans.h"
#include"entitys.h"
#include"self_stat.h"
#include"output_config.h"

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
//                                                 ├─ 1 - при сл запуске обновит список
//                                                 └─ 0 - ничего
//                                                 <Hero*> shop_heroes - список героев в асортименте
//                                                 ├─ список героев
//                                                 ├─ покупка героев
//                                                 ├─ обновление спска
//                                                 ├─ проверки
//                                                 └─ работа с вводом
//                                                     ├─ 'b' + номер              :: [self_stat.h : set(номер)]
//                                                     ├─ 's' - Stroge_flag = 0    :: [State::shop()]
//                                                     └─ '░' - возврат в меню     :: [State::menu()]
  void shop();

//                                                 выбор квесто сложный и простой
  void quest_selection();

//                                                 голда отряд с хп и статами 
  void self_review();

//                                                 меню
//                                                 ├─ shop()
//                                                 ├─ quest_selection()
//                                                 └─ self_review()
//                                                 если вводить неправильно будет злится и краснеть)
  void menu();

};



#endif //CONSOLE_BODY_H_ 