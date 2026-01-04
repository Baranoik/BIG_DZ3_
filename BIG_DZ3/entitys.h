#ifndef ENTITYS_H_
#define ENTITYS_H_

#include<iostream>
#include<vector>
#include<random>
#include"constans.h"
#include"config.h"

extern std::random_device rd;
extern std::default_random_engine gen;

//                                                 исключительно ради коректной работы

class Hero;

/*
                                                   SinglTone структура харнения данных о героях <имя, уровень>
                                                   подключена к классу Hero
                                                   позволяет сохронять уникальность имен
                                                   и считать актульный уровень персонажей в лавке
                                                   !! расчитываю использовать в расчете сложности квеста
*/  
struct Hero_lv_base{

 private:

  static Hero_lv_base* instance;
  std::vector<std::pair<std::string, int>> base;
  int average_lv;

//                                                 сразу задает авглв 
//                                                 чтоб небыло проблмемм с первыми героями пока список пуст  
  Hero_lv_base();
 
 public:

  static Hero_lv_base& get_instance();

//                                                 just getter
int get_avglv();
//                                                 подсчет актуального уровня героев
  void calc();
//                                                 добавление нового героя
  void add(Hero&);
//                                                 проверка на наличие в базе
  bool in(std::string);
//                                                 удаление улемента
  void del(std::string);
//                                                 изменения уровня в базе на случай лв апа
  void edit(Hero&);
//                                                 возвращает рамер масива
  int size();

};

#define BASE Hero_lv_base::get_instance()

//                                                 виртуальный класс под всех сущест
class Entity{

 protected:
//                                                 just stat
  int armor;
//                                                 just stat
  int max_hp;
//                                                 just stat
  int max_mana;
//                                                 just stat
  double damage;
//                                                 актульное хп героя
  int curent_hp;
//                                                 актульное хп героя
  int curent_mana;


 public:
//                                                 just getter
  int get_armor();
//                                                 just getter
  int get_max_hp();
//                                                 just getter
  int get_max_mana();
//                                                 just getter
  double get_damage();
//                                                 just getter
  int get_curent_hp();
//                                                 just getter
  int get_curent_mana();

//                                                 фул отхил
//                                                 при создании персонажа
//                                                 !! расчитываб использвать как функцию в лавке
//                                                 !! и в боевке как скил какойнибудь (или вторую фазу)
  void pure_heal();
};



//                                                 список всех ролей
//                                                 !!! задумка использовать это как аргумант функции действий в боевке
enum ROLE{
/*
                                                   Воин
                                                   BASE_ARMOR 2
                                                   ARMOR_MULTYPLAER 2                                                   
                                                   BASE_HP 3
                                                   HPBAR_MULTYPLAER 2
                                                   BASE_MANA 1
                                                   MANA_MULTYPLAER 1
                                                   DMG_MULTYPLAER 1.5
                                                   
                                                   "Прикрытие"
                                                   Защищает 1 + (уровень / 2) случайных союзников.
                                                   Союзники переходят в статус, аналогичный действию “Защищаться”.
                                                   Бонус защиты: +50% + (5% * уровень)
                                                   Стоимость: 10 + (2 * уровень) MP
*/  
  WARIOR = 0,
/*
                                                   Маг
                                                   BASE_ARMOR 0
                                                   ARMOR_MULTYPLAER 1                                                   
                                                   BASE_HP 1
                                                   HPBAR_MULTYPLAER 1
                                                   BASE_MANA 2
                                                   MANA_MULTYPLAER 5
                                                   DMG_MULTYPLAER 1.5
                                                   
                                                   "Огненный шар"
                                                   Урон: (150% + 10% * уровень) от атаки двум случайным врагам
                                                   Стоимость: 15 + (3 * уровень) MP                                              
                                                 
*/  
  WARLOK = 1,
/*
                                                   Лучник
                                                   BASE_ARMOR 2
                                                   ARMOR_MULTYPLAER 1                                                   
                                                   BASE_HP 2
                                                   HPBAR_MULTYPLAER 1
                                                   BASE_MANA 3
                                                   MANA_MULTYPLAER 1
                                                   DMG_MULTYPLAER 3.0
                                                   
                                                   "Выстрел Гадюки"
                                                   Урон: (120% + 8% * уровень) атаки выбранному врагу
                                                   Восстанавливает 10 + (3 * уровень) MP случайному союзнику
                                                   Стоимость: 12 + (2 * уровень) MP                        
*/
  RANGER = 2,
/*
                                                   Жрец
                                                   BASE_ARMOR 1
                                                   ARMOR_MULTYPLAER 1                                                   
                                                   BASE_HP 1
                                                   HPBAR_MULTYPLAER 2
                                                   BASE_MANA 4
                                                   MANA_MULTYPLAER 2
                                                   DMG_MULTYPLAER 1.0
                                                   
                                                   "Лечение"
                                                   Восстанавливает 30 + (8 * уровень) HP случайному раненому союзнику
                                                   Если все здоровы: 15 + (4 * уровень) HP себе
                                                   Стоимость: 20 + (3 * уровень) MP            
*/
  CLERIK = 3,
};

//                                                 класс для героев
class Hero : public Entity{

 private:
//                                                 just stat
  std::string name;
//                                                 just stat
  ROLE role;
//                                                 just stat
//                                                 все перснажи минимум первого уровня 
  int level = 1;  

  static RoleConfigs role_configs;
    
  void apply_base_stats();
  void apply_growth_stats();
    
 public:

  static const RoleStats& get_role_stats(ROLE role);

//                                                 just getter
  std::string get_name();
//                                                 just getter
  ROLE get_role();
//                                                 just getter
  int get_level();
//                                                 для вывода работает через ROLE
  std::string get_str_role();

//                                                 повышение уровня
//                                                 1
//                                                 просто пирощает статы
//                                                 0
//                                                 сразу меняет в Hero_lv_base  
//                                                 учитывает роли и взависимости от роли
//                                                 у статов свои приросты (смотри constans.h)
  void lv_up(bool);
//                                                 случайно генерируется
//                                                 сразу добовлятся в Hero_lv_base
  Hero();
//                                                 нужен для корректной работы Hero_lv_base
  ~Hero();
};


//                                                 первая часть в генерации имени
extern std::string prefix[ARR_LENGH_OF_NAME_PARTS];

//                                                 вторая часть в генерации имени
extern std::string core[ARR_LENGH_OF_NAME_PARTS];

//                                                 третья часть в генерации имени
extern std::string suffix[ARR_LENGH_OF_NAME_PARTS];

//                                                 все имена длинной в 12 сиволов 
//                                                 вне зависимости от количесва в них букв
std::string generate_random_name();


#endif // ENTITYS_H_