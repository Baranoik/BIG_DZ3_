#include"entitys.h"

std::random_device rd;
std::default_random_engine gen(rd());

RoleConfigs Hero::role_configs;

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
        ans.resize(NAME_LENGH, ' ');
        return ans;
    }
  }
};



//=================================================
//                                             Hero


const RoleStats& Hero::get_role_stats(ROLE role_t) {
  return role_configs.getStats(static_cast<int>(role_t));
};

std::string Hero::get_name(){return name;};

ROLE Hero::get_role(){return role;};

int Hero::get_level(){return level;};

std::string Hero::get_str_role(){
  std::string ans;
  switch (role)
  {
  case WARIOR:
    ans = "Warrior";
    break;
  case WARLOK:
    ans = "Warlock";
    break;
  case RANGER:
    ans = "Ranger";
    break;
  case CLERIK:
    ans = "Cleric";
    break;
  default:
    ans = "ERROR  - NON VALID ROLE";
    break;
  }

  if (ans == "ERROR  - NON VALID ROLE"){
    ERROR("GET_STR_ROLE() INCORET INPUT : NON VALID ROLE");
    return ans;}
  else{
    ans.resize(ROLE_LENGH, ' ');
    return ans;
  }
};

void Hero::print(bool extension){
  std::cout<<
  "=================================="<<"\n";

  std::string name = this->get_name();
  name.resize(OUTPUT_WIDTH,'=');
  std::cout << name << "\n";
      
  // ROLE
  std::string role_str = this->get_str_role();
  std::string lv_str = std::to_string(this->get_level());
  lv_str.insert(0,LENGHT_OF_MAX_HERO_INT_STR - lv_str.size(),'0');
  std::string role_lv = role_str + ' ' + lv_str + ' ';
  role_lv.resize(OUTPUT_WIDTH,'=');
  std::cout << role_lv <<"\n";

  // HP
  std::string hp_str = "HP: " + std::to_string(this->get_curent_hp()) 
                        + "/" + std::to_string(this->get_max_hp()) + ' ';
  hp_str.resize(OUTPUT_WIDTH, '=');
  std::cout << hp_str << "\n";

  if (extension) {
    // MANA
    std::string mana_str = "MANA: " + std::to_string(this->get_curent_mana()) 
                          + "/" + std::to_string(this->get_max_mana()) + ' ';
    mana_str.resize(OUTPUT_WIDTH, '=');
    std::cout << mana_str << "\n";
    
    // ARMOR
    std::string armor_str = "ARMOR: " + std::to_string(this->get_armor()) + ' ';
    armor_str.resize(OUTPUT_WIDTH, '=');
    std::cout << armor_str << "\n";
    
    // DAMAGE
    std::string damage_str = "DMG: " + std::to_string(this->get_damage()) + ' ';
    damage_str.resize(OUTPUT_WIDTH, '=');
    std::cout << damage_str << "\n";
  }
};


void Hero::apply_base_stats() {
  const RoleStats& stats = get_role_stats(role);
  
  armor = stats.base.base_role_armor;
  max_hp = BASE_HP * stats.base.base_role_hp;
  max_mana = BASE_MANA * stats.base.base_role_mana;
  damage = BASE_DMG * stats.base.base_role_damage;
};

void Hero::apply_growth_stats() {
  const RoleStats& stats = get_role_stats(role);
  
  armor += stats.growth.growth_role_armor;                
  max_hp += stats.growth.growth_role_hp;                 
  max_mana += stats.growth.growth_role_mana;              
  damage += stats.growth.growth_role_damage; 
};

void Hero::lv_up(bool incialization){
  level+=1;
  apply_growth_stats();
  
  if(!incialization){BASE.edit(*this);}
  pure_heal();
};

Hero::Hero(){
  std::uniform_int_distribution<int> rand_role(0, role_configs.getRoleCount() - 1);

  name = generate_random_name();
  role = static_cast<ROLE>(rand_role(gen));
  
  apply_base_stats();
  
  while(level < BASE.get_avglv()){lv_up(1);}

  pure_heal();
  BASE.add(*this);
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
  Hero s2;
  std::cout<< sss.get_name() << "\t"<< sss.get_str_role() << "\tlv- " << sss.get_level() <<"\n"
  << ssss.get_name() << "\t"<< ssss.get_str_role() << "\tlv- " << ssss.get_level() <<"\n"
  << s.get_name() << "\t"<< s.get_str_role() << "\tlv- " << s.get_level() << "\n"
  << BASE.size() << "\n";
};
*/