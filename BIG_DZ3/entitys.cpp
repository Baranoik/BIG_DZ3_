#include"entitys.h"
#include"constans.h"

std::random_device rd;
std::default_random_engine gen(rd());



//=================================================

int Entity::get_armor(){return armor;};
int Entity::get_max_hp(){return max_hp;};
int Entity::get_max_mana(){return max_mana;};
int Entity::get_curent_hp(){return curent_hp;};
int Entity::get_curent_mana(){return curent_mana;};
double Entity::get_damage(){return damage;};
void Entity::pure_heal(){
    curent_hp = max_hp;
    curent_mana = max_mana;
}

//=================================================


std::string prefix[ARR_LENGH_OF_NAME_PARTS] {"Al", "Ed", "Wil", "Rob", "Har", "Jon", "Rich", "Geoff", "Hen", "Thom"};
std::string core[ARR_LENGH_OF_NAME_PARTS] {"bert", "ward", "liam", "ard", "old", "son", "mond", "frey", "ry", "mas"};
std::string suffix[ARR_LENGH_OF_NAME_PARTS] {"son", "er", "ard", "ton", "field", "worth", "man", "wick", "ley", "ham"};

std::string generate_random_name() {
  while (true){}
    std::uniform_int_distribution<int> dist(0, ARR_LENGH_OF_NAME_PARTS - 1);
    std::string ans = prefix[dist(gen)] + core[dist(gen)] + suffix[dist(gen)];
    if (!BASE.in(ans)){
        return ans;
    }
};


//=================================================

std::string Hero::get_name(){return name;};
ROLE Hero::get_role(){return role;};
int Hero::get_level(){return level;};
std::string Hero::get_str_role(){
  
  switch (role)
  {
  case WARIOR:
    return "Warrior";
  case WARLOK:
    return "Warlock";
  case RANGER:
    return "Ranger";
  case CLERIK:
    return "Cleric";
  }
  return "ERROR  - NON VALID ROLE";
};

void Hero::lv_up(){
  level+=1;

  switch (role){
  case WARIOR:

    armor += WARIOR_ARMOR_MULTYPLAER;
    max_hp += WARIOR_HPBAR_MULTYPLAER;
    max_mana += WARIOR_MANA_MULTYPLAER;
    damage += WARIOR_DMG_MULTYPLAER;
    break;
  case WARLOK:

    armor += WARLOK_ARMOR_MULTYPLAER;
    max_hp += WARLOK_HPBAR_MULTYPLAER;
    max_mana += WARIOR_MANA_MULTYPLAER;
    damage += WARLOK_DMG_MULTYPLAER;
    break;
  case RANGER:

    armor += RANGER_ARMOR_MULTYPLAER;
    max_hp += RANGER_HPBAR_MULTYPLAER;
    max_mana += RANGER_MANA_MULTYPLAER;
    damage += RANGER_DMG_MULTYPLAER;
    break;
  case CLERIK:

    armor += CLERIK_ARMOR_MULTYPLAER;
    max_hp += CLERIK_HPBAR_MULTYPLAER;
    max_mana += CLERIK_MANA_MULTYPLAER;
    damage += CLERIK_DMG_MULTYPLAER;
    break;}

  BASE.edit(*this);
  pure_heal();
};

Hero::~Hero(){
    BASE.del(get_name());
}

Hero::Hero(){
  std::uniform_int_distribution<int> rand_role(0, ROLE_COUNT - 1);

  name = generate_random_name();
  role = ROLE(rand_role(gen));


  int role_modifaer = role/10 +1;
  max_hp = BASE_HP * role_modifaer;
  max_mana = BASE_MANA + (BASE_MANA / role_modifaer);
  damage = 2;
    switch (role){
  case WARIOR: 
    damage *= WARIOR_DMG_MULTYPLAER;
    break;
  case WARLOK:
    damage *= WARLOK_DMG_MULTYPLAER;
    break;
  case RANGER:
    damage *= RANGER_DMG_MULTYPLAER;
    break;
  case CLERIK:
    damage *= CLERIK_DMG_MULTYPLAER;
    break;}

  base_armor = BASE.get_avglv()/2 + 1;

  while(level, level < BASE.get_avglv()){
    lv_up();
  }

  pure_heal();
  BASE.add(*this);
};

//=================================================
extern Hero_lv_base BASE;

int Hero_lv_base::get_avglv() {return average_lv;};

void Hero_lv_base::calc() {

  int sum = 0;
  for (const auto& hero : base) {
      sum += hero.second; 
  }
  average_lv = sum / base.size();
}

void Hero_lv_base::add(Hero append) {
  base.push_back(std::pair(append.get_name(), append.get_level()));
  calc();
}

bool Hero_lv_base::in(std::string target) {
  for (int i = 0; i < base.size(); i++) {
    if (base[i].first == target) {
      return true;
    }
  }
  return false;
}

void Hero_lv_base::del(std::string target) {
  for (int i = 0; i < base.size(); i++) {
    if (base[i].first == target) {
      base.erase(base.begin() + i);
      calc();
      return;
      }
  }
};




void Hero_lv_base::edit(Hero target){
  for (int i = 0; i < base.size(); i++) {
    if (base[i].first == target.get_name()) {
      base[i].second = target.get_level();
      return;
    }
};