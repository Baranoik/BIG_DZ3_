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

const Ability& Hero::get_ability() const {
    return get_role_stats(role).ability;
}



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



void Hero::apply_base_stats() {
  const RoleStats& stats = get_role_stats(role);
  
  armor = stats.base.base_armor;
  max_hp = BASE_HP * stats.base.base_hp;
  max_mana = BASE_MANA * stats.base.base_mana;
  damage = BASE_DMG * stats.base.base_damage;
};

void Hero::apply_growth_stats() {
  const RoleStats& stats = get_role_stats(role);
  
  armor += stats.growth.growth_armor;                
  max_hp += stats.growth.growth_hp;                 
  max_mana += stats.growth.growth_mana;              
  damage += stats.growth.growth_damage; 
};

std::vector<double> Hero::calculate_ability_effects() const {
    const Ability& ability = get_ability();
    std::vector<double> result(13, 0.0);
    
    // Вычисляем все параметры с учетом уровня
    result[DMG_MULT_BASE] = ability.get_param(DMG_MULT_BASE) + 
                           ability.get_param(DMG_MULT_GROWTH) * (level - 1);
    
    result[HEAL_BASE] = ability.get_param(HEAL_BASE) + 
                       ability.get_param(HEAL_GROWTH) * (level - 1);
    
    result[MANA_RESTORE_BASE] = ability.get_param(MANA_RESTORE_BASE) + 
                               ability.get_param(MANA_RESTORE_GROWTH) * (level - 1);
    
    result[DEFENSE_BONUS_BASE] = ability.get_param(DEFENSE_BONUS_BASE) + 
                                ability.get_param(DEFENSE_BONUS_GROWTH) * (level - 1);
    
    result[TARGET_COUNT] = ability.get_param(TARGET_COUNT);
    
    result[PROTECTED_ALLIES_BASE] = ability.get_param(PROTECTED_ALLIES_BASE) + 
                                   ability.get_param(PROTECTED_ALLIES_GROWTH) * (level - 1);
    
    result[SELF_HEAL_BASE] = ability.get_param(SELF_HEAL_BASE) + 
                            ability.get_param(SELF_HEAL_GROWTH) * (level - 1);
    
    return result;
}

double Hero::get_ability_effect(int param_index) const {
    std::vector<double> effects = calculate_ability_effects();
    if (param_index >= 0 && param_index < static_cast<int>(effects.size())) {
        return effects[param_index];
    }
    return 0.0;
}

int Hero::calculate_ability_mana_cost() const {
    const Ability& ability = get_ability();
    return ability.base_mana_cost + (ability.mana_cost_per_level * (level - 1));
}

bool Hero::can_use_ability() const {
    return curent_mana >= calculate_ability_mana_cost();
}

std::vector<double> Hero::use_ability() {
    if (!can_use_ability()) {
        return std::vector<double>();
    }
    
    curent_mana -= calculate_ability_mana_cost();
    std::vector<double> effects = calculate_ability_effects();
    
    // Добавляем идентификатор роли и стоимость маны в начало
    effects.insert(effects.begin(), calculate_ability_mana_cost());
    effects.insert(effects.begin(), static_cast<double>(role));
    
    return effects;
}


void Hero::print_ability_info() const {
    const Ability& ability = get_ability();
    int mana_cost = calculate_ability_mana_cost();
    std::vector<double> effects = calculate_ability_effects();
    
    std::cout << "==================================\n";
    std::string ability_name = "[" + ability.name + "] ";
    ability_name.resize(OUTPUT_WIDTH, '=');
    std::cout << ability_name << "\n";
    
    std::string cost_str = "Cost: " + std::to_string(mana_cost) + " MP ";
    cost_str.resize(OUTPUT_WIDTH, '=');
    std::cout << cost_str << "\n";
    
    std::string desc = ability.description + " ";
    desc.resize(OUTPUT_WIDTH, '=');
    std::cout << desc << "\n";
    
    // Формируем детальную информацию через цикл for с switch
    std::vector<std::string> effect_details;
    
    for (int i = 0; i < 13; i++) {
        double value = effects[i];
        
        switch (i) {
            case DMG_MULT_BASE: {
                if (value > 0) {
                    std::string dmg_str = "Damage: " + std::to_string(static_cast<int>(value)) + "%";
                    if (effects[TARGET_COUNT] > 0) {
                        dmg_str += " to " + std::to_string(static_cast<int>(effects[TARGET_COUNT])) + " targets";
                    } else {
                        dmg_str += " to single target";
                    }
                    effect_details.push_back(dmg_str);
                }
                break;
            }
            
            case HEAL_BASE: {
                if (value > 0) {
                    std::string heal_str = "Healing: " + std::to_string(static_cast<int>(value)) + " HP";
                    effect_details.push_back(heal_str);
                }
                break;
            }
            
            case MANA_RESTORE_BASE: {
                if (value > 0) {
                    std::string mana_str = "Mana restore: " + std::to_string(static_cast<int>(value)) + " MP";
                    effect_details.push_back(mana_str);
                }
                break;
            }
            
            case DEFENSE_BONUS_BASE: {
                if (value > 0) {
                    std::string def_str = "Defense bonus: +" + std::to_string(static_cast<int>(value)) + "%";
                    effect_details.push_back(def_str);
                }
                break;
            }
            
            case PROTECTED_ALLIES_BASE: {
                if (value > 0) {
                    std::string allies_str = "Protects: " + std::to_string(static_cast<int>(value)) + " allies";
                    effect_details.push_back(allies_str);
                }
                break;
            }
            
            case SELF_HEAL_BASE: {
                if (value > 0) {
                    std::string self_str = "Self healing: " + std::to_string(static_cast<int>(value)) + " HP";
                    effect_details.push_back(self_str);
                }
                break;
            }
            
            // Игнорируем параметры роста и TARGET_COUNT (уже обработан в DMG_MULT_BASE)
            case DMG_MULT_GROWTH:
            case HEAL_GROWTH:
            case MANA_RESTORE_GROWTH:
            case DEFENSE_BONUS_GROWTH:
            case PROTECTED_ALLIES_GROWTH:
            case SELF_HEAL_GROWTH:
            case TARGET_COUNT:
                break;
                
            default:
                break;
        }
    }
    
    // Выводим все эффекты
    for (const auto& detail : effect_details) {
        std::string detail_line = detail + " ";
        detail_line.resize(OUTPUT_WIDTH, '=');
        std::cout << detail_line << "\n";
    }
    
    if (effect_details.empty()) {
        std::string no_effects = "No active effects ";
        no_effects.resize(OUTPUT_WIDTH, '=');
        std::cout << no_effects << "\n";
    }
}

void Hero::print(bool extension) {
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
        
        // ABILITY (новая секция - краткая информация)
        this->print_ability_info();
    }
};

void Hero::print_short() {

    bool can_cast = can_use_ability();
    
    std::string prefix = can_cast ? "[✖] " : "[⊹] ";
    std::string info = prefix + name + " HP:" + std::to_string(get_curent_hp()) + 
                      "/" + std::to_string(get_max_hp());
      
    info += " ";
    info.resize(OUTPUT_WIDTH, '=');
    std::cout << info << "\n";
}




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
//                                           Enemy
EnemyConfigs Enemy::enemy_configs;

Enemy::Enemy(EnemyType enemy_type) : type(enemy_type) {
  initialize_enemy();
}

void Enemy::initialize_enemy() {
  const EnemyStats& stats = get_enemy_stats(type);
  
  //                                                 установка базовых статов из конфига
  armor = stats.base.base_armor;
  max_hp = stats.base.base_hp;
  max_mana = stats.base.base_mana;
  damage = static_cast<double>(stats.base.base_damage);
  
  //                                                 установка дополнительных полей
  name = stats.name;
  difficulty = stats.difficulty;
  is_boss = stats.is_boss;
  
  //                                                 полное здоровье и мана при создании
  pure_heal();
}

EnemyType Enemy::get_type() { return type; }
std::string Enemy::get_name() { return name; }
double Enemy::get_difficulty() { return difficulty; }
bool Enemy::get_is_boss() { return is_boss; }

void Enemy::print(bool extended) {
  std::cout << "==================================\n";
  
  std::string enemy_name = name;
  if (is_boss) {
    enemy_name = "[BOSS] " + enemy_name;
  }
  enemy_name = enemy_name + " ";
  enemy_name.resize(OUTPUT_WIDTH, '=');
  std::cout << enemy_name << "\n";
  
  //                                                 сложность (аналог уровня)
  std::string diff_str = "Difficulty: " + std::to_string(difficulty) + " ";
  diff_str.resize(OUTPUT_WIDTH, '=');
  std::cout << diff_str << "\n";
  
  //                                                 HP
  std::string hp_str = "HP: " + std::to_string(get_curent_hp()) 
                      + "/" + std::to_string(get_max_hp()) + ' ';
  hp_str.resize(OUTPUT_WIDTH, '=');
  std::cout << hp_str << "\n";
  
  if (extended) {
    //                                                 Броня
    std::string armor_str = "Armor: " + std::to_string(get_armor()) + ' ';
    armor_str.resize(OUTPUT_WIDTH, '=');
    std::cout << armor_str << "\n";
    
    //                                                 Урон
    std::string dmg_str = "Damage: " + std::to_string(static_cast<int>(get_damage())) + ' ';
    dmg_str.resize(OUTPUT_WIDTH, '=');
    std::cout << dmg_str << "\n";
    
    //                                                 Мана (если есть)
    if (get_max_mana() > 0) {
      std::string mana_str = "Mana: " + std::to_string(get_curent_mana()) 
                            + "/" + std::to_string(get_max_mana()) + ' ';
      mana_str.resize(OUTPUT_WIDTH, '=');
      std::cout << mana_str << "\n";
    }
    
    //                                                 Описание
    const EnemyStats& stats = get_enemy_stats(type);
    std::string desc = stats.description;
    if (desc.length() > OUTPUT_WIDTH - 4) {
      desc = desc.substr(0, OUTPUT_WIDTH - 7) + "...";
    }
    desc.resize(OUTPUT_WIDTH, '=');
    std::cout << desc << "\n";
  }
}

void Enemy::print_short() {
  std::string enemy_name = name;
  if (is_boss) {
    enemy_name = "[BOSS]" + enemy_name;
  }
  
  std::string info = enemy_name + " HP:" + std::to_string(get_curent_hp()) + "/" + std::to_string(get_max_hp()) + " ";
  info.resize(OUTPUT_WIDTH, '=');
  std::cout << info << "\n";
}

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

  SPACE
  ssss.print(true);

  std::cout << "\n=== ENEMY SYSTEM DEMONSTRATION ===\n\n";
  
  //                                                 создание врагов разных типов
  Enemy rat(RAT);
  std::cout << "Rat (Difficulty 0.5):\n";
  rat.print(false);
  
  std::cout << "\n";
  
  Enemy wolf(WOLF);
  std::cout << "Wolf (Difficulty 1.0):\n";
  wolf.print(false);
  
  std::cout << "\n";
  
  Enemy zombie(ZOMBIE);
  std::cout << "Zombie (Difficulty 2.0):\n";
  zombie.print(true);
  
  std::cout << "\n";
  
  Enemy dragon(DRAGON_BOSS);
  std::cout << "Dragon Boss (Difficulty 10.0):\n";
  dragon.print(true);
  
  std::cout << "\n=== SHORT FORMAT DEMO ===\n\n";
  
  //                                                 демонстрация короткого формата

  s.print_short();
  sss.print_short();
  ssss.print_short();
  s2.print_short();
  SPACE
  rat.print_short();
  wolf.print_short();
  zombie.print_short();
  dragon.print_short();
  
  //                                                 проверка геттеров
  std::cout << "\n=== GETTERS TEST ===\n";
  std::cout << "Dragon name: " << dragon.get_name() << "\n";
  std::cout << "Dragon difficulty: " << dragon.get_difficulty() << "\n";
  std::cout << "Dragon is boss: " << (dragon.get_is_boss() ? "YES" : "NO") << "\n";
  std::cout << "Dragon HP: " << dragon.get_curent_hp() << "/" << dragon.get_max_hp() << "\n";
  std::cout << "Dragon damage: " << dragon.get_damage() << "\n";
  
  return 0;
}
*/