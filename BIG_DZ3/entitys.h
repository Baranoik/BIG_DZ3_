#include<iostream>
#include<vector>
#include<random>
#include"constans.h"

extern std::random_device rd;
extern std::default_random_engine gen;

//                                                 виртуальный класс под всех сущест
class Entity{

 protected:

  int armor;
  int max_hp;
  int max_mana;
  int curent_hp;
  int curent_mana;
  double damage;

 public:
//                                                 just getter
  int get_armor();
//                                                 just getter
  int get_max_hp();
//                                                 just getter
  int get_max_mana();
//                                                 just getter
  int get_curent_hp();
//                                                 just getter
  int get_curent_mana();
//                                                 just getter
  double get_damage();
//                                                 фул отхил
//                                                 при создании персонажа
//                                                 !! расчитываб использвать как функцию в лавке
//                                                 !! и в боевке как скил какойнибудь (или вторую фазу)
  void pure_heal();
};


//                                                 список всех ролей
//                                                 !!! задумка использовать это как аргумант функции действий в боевке
enum ROLE{
  WARIOR = 11,
  WARLOK = 1,
  RANGER = 10,
  CLERIK = 2,
  ROLE_COUNT = 4
};

//                                                 первая часть в генерации имени
extern std::string prefix[ARR_LENGH_OF_NAME_PARTS];
//                                                 вторая часть в генерации имени
extern std::string core[ARR_LENGH_OF_NAME_PARTS];
//                                                 третья часть в генерации имени
extern std::string suffix[ARR_LENGH_OF_NAME_PARTS];

std::string generate_random_name();

//                                                 класс для героев
class Hero : public Entity{

 private:

  std::string name;
  ROLE role;
  int level = 1;
  int base_armor = 1;
  

 public:
//                                                 just getter
  std::string get_name();
//                                                 just getter
  ROLE get_role();
//                                                 just getter
  int get_level();
//                                                 для вывода работает через ROLE
  std::string get_str_role();

//                                                 повышение уровня
//                                                 сразу меняет в Hero_lv_base  
//                                                 учитывает роли и взависимости от роли
//                                                 у статов свои приросты (смотри constans.h)
  void lv_up();
//                                                 случайно генерируется
//                                                 сразу добовлятся в Hero_lv_base
  Hero();
//                                                 нужен для корректной работы Hero_lv_base
  ~Hero();
};

/*
                                                   структура харнения данных о героях <имя, уровень>
                                                   подключена к классу Hero
                                                   позволяет сохронять уникальность имен
                                                   и считать актульный уровень персонажей в лавке
                                                   !! расчитываю использовать в расчете сложности квеста
*/  
struct Hero_lv_base{

 private:
  std::vector<std::pair<std::string, int>> base;
  int average_lv = 1;
 
 public:

//                                                 just getter
int get_avglv();
//                                                 подсчет актуального уровня героев
  void calc();
//                                                 добавление нового героя
  void add(Hero);
//                                                 проверка на наличие в базе
  bool in(std::string);
//                                                 удаление улемента
  void del(std::string);
//                                                 изменения уровня в базе на случай лв апа
  void edit(Hero);
  
  Hero_lv_base();
};
