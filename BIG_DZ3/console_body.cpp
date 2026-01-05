#include"console_body.h"

char State::cin() {
  int ch;
  system("stty raw -echo");
  ch = getchar();
  system("stty sane");
  return ch;
};


void State::menu();

void State::self_review(){
  SETUP_BASE_COLOR

  int input;
  int counter = 0 ;
  std::cout<<"=================================="<<"\n"
           <<"Squad                  ==========="<<"\n";

  std::string gold_str = std::to_string(PLAYER.get_gold());
  gold_str.insert(0, LENGHT_OF_MAX_PLAER_GOLD_STR - gold_str.size(),'0');
  gold_str = " " + gold_str;
  gold_str.insert(0, OUTPUT_WIDTH - (LENGHT_OF_MAX_PLAER_GOLD_STR + 3),'=');
  std::cout<<gold_str << "\n";

  std::cout<<
    "=================================="<<"\n";

  for(int i = 1 ; i <= SQUAD_SIZE; i++ ){
    if (PLAYER.get_squad(i) != nullptr){

      // NAME
      std::string name = PLAYER.get_squad(i)->get_name();
      name.resize(OUTPUT_WIDTH,'=');
      std::cout << name << "\n";
      
      // ROLE
      std::string role_str = PLAYER.get_squad(i)->get_str_role();
      role_str.resize(OUTPUT_WIDTH,'=');
      std::cout << role_str <<"\n";

      // LV
      std::string lv_str = std::to_string(PLAYER.get_squad(i)->get_level());
      lv_str.insert(0,LENGHT_OF_MAX_HERO_INT_STR - lv_str.size(),'0');
      lv_str.resize(OUTPUT_WIDTH,'=');
      std::cout << lv_str << "\n";

      // HP
      std::string hp_str = "HP: " + std::to_string(PLAYER.get_squad(i)->get_curent_hp()) 
       + "/" + std::to_string(PLAYER.get_squad(i)->get_max_hp());
       hp_str.resize(OUTPUT_WIDTH, '=');
      std::cout << hp_str << "\n";
            
      // Мана
      std::string mana_str = "Mana: " + std::to_string(PLAYER.get_squad(i)->get_curent_mana()) 
      + "/" + std::to_string(PLAYER.get_squad(i)->get_max_mana());
      mana_str.resize(OUTPUT_WIDTH, '=');
      std::cout << mana_str << "\n";
            
      // Урон
      std::string damage_str = "DPS: " + std::to_string(PLAYER.get_squad(i)->get_damage());
      damage_str.insert(0,LENGHT_OF_MAX_HERO_INT_STR - damage_str.size(),'0');
      damage_str.resize(OUTPUT_WIDTH, '=');
      std::cout << damage_str << "\n";
            
      // Броня
      std::string armor_str = "ARMOR: " + std::to_string(PLAYER.get_squad(i)->get_armor());
      armor_str.insert(0,LENGHT_OF_MAX_HERO_INT_STR - armor_str.size(),'0');
      armor_str.resize(OUTPUT_WIDTH, '=');
      std::cout << armor_str << "\n";
            
      std::cout << "==================================\n";
      counter++;
      }
    }
    
  if (counter == 0) {  
    std::cout << "You got no heros in you're squad =\n";
  }
    
  std::cout<< "==================================\n";
  std::cout<< "=  Press any button to continue  =\n";
  State::cin();
  State::menu();
};


void State::start_skrin(){
  SETUP_BASE_COLOR

  std::cout << "\n"
  << "|#+----------------------------+#|\n"
  << "|+-===--=======================-+|\n"
  << "|-=================--===========-|\n"
  << "|-=----- RAVANDIL's QUEST -----=-|\n"
  << "|-==============================-|\n"
  << "|+-=====--=============--=====--+|\n"
  << "|#+----------------------------+#|\n"
  << "=  Press any button to continue  =\n";

  State::cin();

  State::menu();
};

void State::menu(){
  char input;
  std::cout<<
    "=================================="<<"\n"
  <<"Shope            (1)   ==========="<<"\n"
  <<"Select a quest   (2)   ==========="<<"\n"
  <<"my squad         (3)   ==========="<<"\n"
  <<"(1/2/3)                ==========="<<"\n"
  <<"=================================="<<"\n";

input = State::cin();

  switch (input)
  {
  case '1':
    State::shop();
    break;

  case '2':
    State::quest_selection();
    break;

  case '3':
    State::self_review();
    break;

  default:
    ERROR_COLOR
    State::menu();
    break;
  }

  SETUP_BASE_COLOR
};


void State::shop(){};

void State::quest_selection(){};

int main(){
  State::start_skrin();
}
