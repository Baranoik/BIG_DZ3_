#include"entitys.h"

std::random_device rd;
std::default_random_engine gen(rd());

//=================================================
//                                           Entity

int Entity::get_armor(){return armor;};
int Entity::get_max_hp(){return max_hp;};
int Entity::get_max_mana(){return max_mana;};
double Entity::get_damage(){return damage;};
int Entity::get_curent_hp(){return curent_hp;};
int Entity::get_curent_mana(){return curent_mana;};
void Entity::pure_heal(){
    curent_hp = max_hp;
    curent_mana = max_mana;
}

//=================================================
//                             generate_random_name

std::string prefix[ARR_LENGH_OF_NAME_PARTS] {"Al", "Ed", "Wil", "Rob", "Har", "Jon", "Rich", "Geoff", "Hen", "Thom"};
std::string core[ARR_LENGH_OF_NAME_PARTS] {"bert", "ward", "liam", "ard", "old", "son", "mond", "frey", "ry", "mas"};
std::string suffix[ARR_LENGH_OF_NAME_PARTS] {"son", "er", "ard", "ton", "field", "worth", "man", "wick", "ley", "ham"};

std::string generate_random_name() {
  while (true){
    std::uniform_int_distribution<int> dist(0, ARR_LENGH_OF_NAME_PARTS - 1);
    std::string ans = prefix[dist(gen)] + core[dist(gen)] + suffix[dist(gen)];
    if (!BASE.in(ans)){
        ans.resize(12, ' ');
        return ans;
    }
  }
};


//=================================================
//                                             Hero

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

void Hero::lv_up(bool incialization){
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
    max_mana += WARLOK_MANA_MULTYPLAER;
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
    break;
  }
  if(!incialization){BASE.edit(*this);}
  pure_heal();
};

Hero::Hero(){
  std::uniform_int_distribution<int> rand_role(1, ROLE_COUNT);

  name = generate_random_name();
  role = ROLE(rand_role(gen));

  damage = BASE_DMG;
    switch (role){
  case WARIOR: 
    armor = WARIOR_BASE_ARMOR;
    max_hp = BASE_HP * WARIOR_BASE_HP;
    max_mana = BASE_MANA * WARIOR_BASE_MANA;
    damage *= WARIOR_DMG_MULTYPLAER;
    break;
  case WARLOK:
    armor = WARLOK_BASE_ARMOR;
    max_hp = BASE_HP * WARLOK_BASE_HP;
    max_mana = BASE_MANA * WARLOK_BASE_MANA;
    damage *= WARLOK_DMG_MULTYPLAER;
    break;
  case RANGER:
    armor = RANGER_BASE_ARMOR;
    max_hp = BASE_HP * RANGER_BASE_HP;
    max_mana = BASE_MANA * RANGER_BASE_MANA;
    damage *= RANGER_DMG_MULTYPLAER;
    break;
  case CLERIK:
    armor = CLERIK_BASE_ARMOR;
    max_hp = BASE_HP * CLERIK_BASE_HP;
    max_mana = BASE_MANA * CLERIK_BASE_MANA;
    damage *= CLERIK_DMG_MULTYPLAER;
    break;
  }
  
  BASE.add(*this);
  
  while(level < BASE.get_avglv()){
    lv_up(1);
  }

  pure_heal();
  BASE.edit(*this);
};

Hero::~Hero(){
  BASE.del(get_name());
}

//=================================================
//                                     Hero_lv_base

int Hero_lv_base::get_avglv() {return average_lv;};

void Hero_lv_base::calc() {
  if (base.size() == 0) { average_lv = 1;}
  else{  
    int sum = 0;
    for (int i = 0; i < base.size(); i++) { sum += base[i].second; }
    average_lv = sum / base.size();
  }
};

void Hero_lv_base::add(Hero& append) {
  base.push_back(std::pair<std::string, int>(append.get_name(), append.get_level()));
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

void Hero_lv_base::edit(Hero& target){
  for (int i = 0; i < base.size(); i++) {
    if (base[i].first == target.get_name()){
      base[i].second = target.get_level();
      calc();
      return;
    }
  }
};

int Hero_lv_base::size(){
  return base.size();
};

Hero_lv_base::Hero_lv_base(){
  average_lv = 1;
};

Hero_lv_base& Hero_lv_base::get_instance() {
  static Hero_lv_base instance;
  return instance;
};

//=================================================
//                                            tests
/*
int main(){
  Hero sss;
  sss.lv_up(0);
  Hero ssss;
  ssss.lv_up(0);
  ssss.lv_up(0);
  Hero s;
  std::cout<< sss.get_name() << "\t"<< sss.get_str_role() << "\tlv- " << sss.get_level() <<"\n"
  << ssss.get_name() << "\t"<< ssss.get_str_role() << "\tlv- " << ssss.get_level() <<"\n"
  << s.get_name() << "\t"<< s.get_str_role() << "\tlv- " << s.get_level() << "\n"
  << BASE.size() << "\n";
};
*/