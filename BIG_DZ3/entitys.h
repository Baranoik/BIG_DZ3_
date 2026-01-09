#ifndef ENTITYS_H_
#define ENTITYS_H_

#include<iostream>
#include<vector>
#include<random>
#include"constans.h"
#include"output_config.h"
#include"role_config.h"
#include"enemy_config.h"

extern std::random_device rd;
extern std::default_random_engine gen;

//                                                 исключительно ради коректной работы

class Hero;

//                                                 ==========================================================

/*                                                 SinglTone структура харнения данных о героях <имя, уровень>
                                                   ├─ base           :: add(); in(); del(); edit(); size()
                                                   ├─ average_lv     :: get_avglv();  calc()
                                                   ❘                                                   
                                                   ├─ instance       :: get_instance()
                                                   └─ Hero_lv_base()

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
 
  Hero_lv_base(const Hero_lv_base&) = delete;
  Hero_lv_base& operator=(const Hero_lv_base&) = delete;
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


//                                                 ==========================================================

//                                                 виртуальный класс под всех сущест
//                                                 ├─ armor       :: get_armor()
//                                                 ├─ max_hp      :: get_max_hp()
//                                                 ├─ max_mana    :: get_max_mana()
//                                                 ├─ damage      :: get_damage()
//                                                 ├─ curent_hp   :: get_curent_hp()
//                                                 ├─ curent_mana :: get_curent_mana()
//                                                 ❘
//                                                 └─ pure_heal()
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

  void mana_restor(){curent_mana = max_mana;}

  void take_damage(int damage) { 
    curent_hp = curent_hp - damage;
    if (curent_hp < 0) {
        curent_hp = 0;
    }
  };

  void waste_mana(int amount) {
    curent_mana = curent_mana - amount;
    if (curent_mana < 0) {
        curent_mana = 0;
    }
  };

//                                                 вывод в консоль
//                                                 (0/1)
//                                                 ├─ 0 - поверхносная инфа
//                                                 └─ 1 - все статы
  virtual void print(bool extension) = 0;
};



//                                                 ==========================================================

//                                                 класс для героев
//                                                 ├─ Entity
//                                                 ❘
//                                                 ├─ name         :: get_name()
//                                                 ├─ role         :: get_role(); get_str_role()
//                                                 ├─ level        :: get_level()
//                                                 ├─ role_configs :: get_role_stats()
//                                                 ❘
//                                                 ├─ apply_base_stats()
//                                                 ├─ apply_growth_stats()
//                                                 ❘
//                                                 ├─ lv_up()
//                                                 ├─ Hero()
//                                                 └─ ~Hero()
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

//                                                 устанавливает базовые статы (уже зависит от роли)
  void apply_base_stats();

//                                                 добавляет статы (уже зависит от роли)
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

//                                                 выыод в консоль 
//                                                 (0/1)
//                                                 ├─ 0 - имя; роль + уровень; хп  
//                                                 └─ 1 - остальные статы
  void print(bool extension)override;  

  void print_short();

  const Ability& get_ability() const;

  int calculate_ability_mana_cost() const;

  bool can_use_ability() const;

  std::vector<double> calculate_ability_effects() const;

  double get_ability_effect(int param_index) const;

  void print_ability_info() const;

  std::vector<double> use_ability();


//                                                 повышение уровня
//                                                 1 -  просто пирощает статы
//                                                 0 -  сразу меняет в Hero_lv_base  
//                                                 учитывает роли и взависимости от роли
//                                                 у статов свои приросты (смотри constans.h)
  void lv_up(bool);

//                                                 случайно генерируется
//                                                 сразу добовлятся в Hero_lv_base
  Hero();

//                                                 нужен для корректной работы Hero_lv_base
  ~Hero();
};

//                                                 ==========================================================

//                                                 первая часть в генерации имени
extern std::string prefix[ARR_LENGH_OF_NAME_PARTS];

//                                                 вторая часть в генерации имени
extern std::string core[ARR_LENGH_OF_NAME_PARTS];

//                                                 третья часть в генерации имени
extern std::string suffix[ARR_LENGH_OF_NAME_PARTS];

//                                                 все имена длинной в NAME_LENGH сиволов 
//                                                 вне зависимости от количесва в них букв
std::string generate_random_name();

//                                                 ==========================================================

//                                                 класс для врагов
//                                                 ├─ Entity
//                                                 ❘
//                                                 ├─ type         :: get_type()
//                                                 ├─ name         :: get_name()
//                                                 ├─ difficulty   :: get_difficulty()
//                                                 ├─ is_boss      :: get_is_boss()
//                                                 ├─ enemy_configs :: get_enemy_stats()
//                                                 ❘
//                                                 ├─ initialize_enemy()
//                                                 ❘
//                                                 ├─ print()
//                                                 ├─ print_short()
//                                                 ├─ Enemy()
//                                                 └─ ~Enemy()
class Enemy : public Entity {

 private:
//                                                 тип врага из EnemyType enum
  EnemyType type;
//                                                 имя врага (фиксированное по типу)
  std::string name;
//                                                 уровень сложности врага (дробный)
  double difficulty;
//                                                 флаг босса
  bool is_boss;

  static EnemyConfigs enemy_configs;

//                                                 инициализация статов врага по типу
  void initialize_enemy();

 public:

//                                                 получение статов врага по типу
  static const EnemyStats& get_enemy_stats(EnemyType type) {
    return enemy_configs.getStats(static_cast<int>(type));
  }

  static int get_enemy_configs_count() {
    return enemy_configs.get_configs_size();
  }
//                                                 just getter
  EnemyType get_type();
//                                                 just getter
  std::string get_name();
//                                                 just getter
  double get_difficulty();
//                                                 just getter
  bool get_is_boss();

//                                                 вывод в консоль 
//                                                 (0/1)
//                                                 ├─ 0 - имя; сложность; хп  
//                                                 └─ 1 - остальные статы + описание
  void print(bool extension) override;

//                                                 для списков
//                                                 ├─ имя + сложность + текущее HP
//                                                 └─ форматирование под OUTPUT_WIDTH
  void print_short();

//                                                 создание врага по типу
//                                                 ├─ фиксированные статы из EnemyConfigs
//                                                 ├─ полное HP и мана
//                                                 └─ тип
  Enemy(EnemyType enemy_type);

//                                                 деструктор 
  ~Enemy() = default;
};


#endif // ENTITYS_H_