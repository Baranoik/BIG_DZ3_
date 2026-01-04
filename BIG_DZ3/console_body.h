#ifndef CONSOLE_BODY_H_
#define CONSOLE_BODY_H_


#include<iostream>
#include<vector>
#include<cstdio>
#include"constans.h"
#include"entitys.h"
#include"self_stat.h"

//                                                 Группа функций консоли
//                                                 ├─ cin() - кастомный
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
//                                                 ├─ гери
//                                                 └─ хилл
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

//                                                 желтый
#define SETUP_BASE_COLOR std::cout<<"\033[33m";

//                                                 красный
#define ENGRY std::cout<<"\033[31m";

#endif //CONSOLE_BODY_H_ 