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
  std::cout<<gold_str << "$=\n";

  std::cout<<"=================================="<<"\n\n";

  for(int i = 1 ; i <= SQUAD_SIZE; i++ ){
    if (PLAYER.get_squad(i) != nullptr){
      
      PLAYER.get_squad(i)->print(0);
      std::cout<<"\n";
      counter++;
      }
    else{
      std::cout<<"==================================\n"
               <<"[⊹] ==============================\n"
               <<"[⊹] ==============================\n"
               <<"[⊹] ==============================\n\n";
    }
    }
    
  if (counter == 0) {  
    std::cout << "You got no heros in you're squad =\n";
  }
    

  std::cout<< "==================================\n";
  std::cout<< "Press 'h' + number to heal ($) ===\n";
  std::cout<< "Press 'r' + num1 num2 to move ====\n";
  std::cout<< "Press 'i' + number to inspect ====\n";
  std::cout<< "Press 'f' + number to remove  ====\n";
  std::cout<< "= Press any other key to return  =\n";
  std::cout<< "==================================\n";
  
  char input_char = State::cin();
  
  switch (input_char) {
    case 'h': {
    
      char number_char = State::cin();
      
      if (number_char < '1' || number_char > '9') {
        GAME_MESSAGE("Invalid input - Enter number !");
        State::self_review();
        break;
      }
      
      int hero_num = number_char - '0';
      
      if (hero_num < 1 || hero_num > SQUAD_SIZE) {
        State::self_review();
        break;
      }
      
      if (PLAYER.get_squad(hero_num) == nullptr) {
        GAME_MESSAGE("No hero at position!");
        State::self_review();
        break;
      }
      
      if (PLAYER.get_gold() < HEAL_PRICE) {
        GAME_MESSAGE("Not enough gold ");
        State::self_review();
        break;
      }
      
      Hero* hero = PLAYER.get_squad(hero_num);
      
      PLAYER.gold_m(HEAL_PRICE);
      hero->pure_heal();
      
      std::cout << "======== Hero fully healed! ========\n";

      system("sleep 1");
      
      State::self_review();
      break;
    }
      
    case 'r': {
      char num1_char = State::cin();
      
      SPACE

      if (num1_char < '1' || num1_char > '9') {
        GAME_MESSAGE("Invalid input - Enter number !");
        State::self_review();
        break;
      }
      
      int from_pos = num1_char - '0';
      
      if (from_pos < 1 || from_pos > SQUAD_SIZE) {
        GAME_MESSAGE("Invalid hero number!");
        SPACE
        State::self_review();
        break;
      }
      
      if (PLAYER.get_squad(from_pos) == nullptr) {
        GAME_MESSAGE("No hero at position ");
        SPACE
        State::self_review();
        break;
      }
      SPACE
      PLAYER.get_squad(from_pos)->print(0);
      std::cout << "===== Enter target or cancel =====\n";

      char num2_char = State::cin();
      
      if (num2_char == 'c' || num2_char == 'C') {
        system("sleep 1");
        SPACE
        State::self_review();
        break;
      }
      
      if (num2_char < '1' || num2_char > '9') {
        GAME_MESSAGE("Invalid input - Enter number or c!");
        SPACE
        State::self_review();
        break;
      }
      
      int to_pos = num2_char - '0';
      
      if (to_pos < 1 || to_pos > SQUAD_SIZE) {
        GAME_MESSAGE("Invalid hero number!");
        SPACE
        State::self_review();
        break;
      }
      
      if (from_pos == to_pos) {

        system("sleep 1");
        State::self_review();
        break;
      }
      
      PLAYER.replace(from_pos, to_pos);
      SPACE
      system("sleep 1");
      State::self_review();
      break;
    }
    
    case 'i': {
      char number_char = State::cin();
      
      if (number_char < '1' || number_char > '9') {
        GAME_MESSAGE("Invalid input - Enter number !");
        State::self_review();
        break;
      }
      
      int hero_num = number_char - '0';
      
      if (hero_num < 1 || hero_num > SQUAD_SIZE) {
        GAME_MESSAGE("Invalid hero number!");
        State::self_review();
        break;
      }
      
      if (PLAYER.get_squad(hero_num) == nullptr) {
        GAME_MESSAGE("No hero at position ");
        State::self_review();
        break;
      }
      
      Hero* hero = PLAYER.get_squad(hero_num);
      
      std::cout << "==================================\n";
      std::cout << "\n[" << (hero_num) << "]\n";
      hero->print(1);
      std::cout << "==================================\n"
                << "= Press any other key to return  =\n";
      
      State::cin();
      State::self_review();
      break;
    }
  
    case 'f': {
  char number_char = State::cin();
  
  if (number_char < '1' || number_char > '9') {
    GAME_MESSAGE("Invalid input - Enter number !");
    State::self_review();
    break;
  }
  
  int hero_num = number_char - '0';
  
  if (hero_num < 1 || hero_num > SQUAD_SIZE) {
    GAME_MESSAGE("Invalid hero number!");
    State::self_review();
    break;
  }
  
  if (PLAYER.get_squad(hero_num) == nullptr) {
    GAME_MESSAGE("No hero at position ");
    State::self_review();
    break;
  }
  
  Hero* hero_to_remove = PLAYER.get_squad(hero_num);
  
  std::cout << "\n==================================\n";
  std::cout << "Hero to remove:                  =\n";
  std::cout << "==================================\n";
  hero_to_remove->print(0);
  std::cout << "==================================\n";
  std::cout << "Press 'y' to confirm removal     =\n";
  std::cout << "=    Press any key to cancel     =\n";
  std::cout << "==================================\n";
  
  char confirm = State::cin();
  
  if (confirm == 'y' || confirm == 'Y') {

    Hero* removed_hero = PLAYER.remove(hero_num);
    
    if (removed_hero != nullptr) {
      delete removed_hero;
      
      std::cout << "\n==================================\n"
                << "Hero removed from position =======\n"
                << "==================================\n";
      system("sleep 1");
    } else {
      GAME_MESSAGE("Failed to remove hero!");
      State::self_review();
      break;
    }
  } else {
    system("sleep 1");
  }
  
  State::self_review();
  break;
  }
    
    default:{
      SPACE
      State::menu();
      break;}
  }
};


bool Stroge_flag = 1;

void State::shop() {
  static std::vector<Hero*> shop_heroes;
  
  
  if (Stroge_flag) {

    for (int i = 0; i < LENGHT_OF_STORE_CHOICE; i++) {
      Hero* new_hero = new Hero();
      shop_heroes.push_back(new_hero);
    }

    Stroge_flag = 0;
  }
  
  std::cout << "==================================\n"
            << "Shop                  ============\n"
            << "==================================\n";

  std::string gold_str = std::to_string(PLAYER.get_gold());
  gold_str.insert(0, LENGHT_OF_MAX_PLAER_GOLD_STR - gold_str.size(),'0');
  gold_str = " " + gold_str;
  gold_str.insert(0, OUTPUT_WIDTH - (LENGHT_OF_MAX_PLAER_GOLD_STR + 3),'=');
  std::cout<<gold_str << "$=\n";

  for (size_t i = 0; i < shop_heroes.size(); i++) {
    std::cout << "\n[" << (i + 1) << "] " + std::to_string((shop_heroes[i]->get_level()) * BASE_HER0_PRICE)+"$\n";
    shop_heroes[i]->print(0);

  }
  
  std::cout << "==================================\n";
  std::string swap_str = "swap heroes - " + std::to_string(SWAP_PRICE) + " g ";
  swap_str.resize(OUTPUT_WIDTH, '=');
  std::cout << "\n" << swap_str << "\n";
  
  std::cout << "==================================\n"
            << "Press 'b' + number to buy a hero =\n"
            << "Press 's' to swap heroes =========\n"
            << "Press 'i' + number to inspect ====\n"
            << "= Press any other key to return  =\n";
  
  char input = State::cin();
  
  SETUP_BASE_COLOR

  switch (input) {
    case 'b': {
      char number_char = State::cin();
      
      if (number_char < '1' || number_char > '9') {
        GAME_MESSAGE("Invalid input! Press 1-4");
        State::shop();
        break;
    }

      int hero_index = number_char - '0';
      
      if (hero_index < 1 || hero_index > LENGHT_OF_STORE_CHOICE) {
        
        GAME_MESSAGE("Invalid selection!");

        State::shop();
        break;
      }
      
      Hero* selected_hero = shop_heroes[hero_index - 1];
      int hero_price = selected_hero->get_level() * BASE_HER0_PRICE;
      

      if (PLAYER.get_gold() < hero_price) {
        
        GAME_MESSAGE("Not enough gold!");

        State::shop();
        break;
      }
      
      if (PLAYER.free_pos() == 0) {

        GAME_MESSAGE("Squad is full (4/4)!");

        State::shop();
        break;
      }
      
      PLAYER.gold_m(hero_price);
      
      shop_heroes.erase(shop_heroes.begin() + (hero_index - 1));
      
      PLAYER.set(selected_hero);
      
      Hero* new_hero = new Hero();
      shop_heroes.push_back(new_hero);
      
      std::cout << "=        Hero purchased!         =\n";
      system("sleep 1");
      SPACE
      State::shop();
      break;
    }
      
    case 's':{
      if (PLAYER.get_gold() >= SWAP_PRICE) {
        PLAYER.gold_m(SWAP_PRICE);
        
        for (auto hero : shop_heroes) {delete hero;}
        shop_heroes.clear();
        
        Stroge_flag = 1;
        
        SPACE

        State::shop();
      } else {
        ERROR_COLOR
        std::cout << "=====    Not enough gold!    =====\n";
        SETUP_BASE_COLOR
        system("sleep 1");
        SPACE
        State::shop();
      }
      break;}
    
    case 'i': {
      char number_char = State::cin();
      
      if (number_char < '1' || number_char > '9') {
        GAME_MESSAGE("Invalid input - Enter number !");
        State::shop();
        break;
      }
      
      int hero_index = number_char - '0';
      
      if (hero_index < 1 || hero_index > LENGHT_OF_STORE_CHOICE) {
        GAME_MESSAGE("Invalid hero number!");
        State::shop();
        break;
      }
      
      Hero* selected_hero = shop_heroes[hero_index - 1];
      int hero_price = selected_hero->get_level() * BASE_HER0_PRICE;
      
      std::cout << "==================================\n";
      std::cout << "\n[" << (hero_index) << "] " + std::to_string((selected_hero->get_level()) * BASE_HER0_PRICE)+"$\n";

      selected_hero->print(1);
      
      std::cout << "==================================\n"
                << "Press 'b' to buy this hero =======\n"
                << "= Press any other key to return  =\n";
      
      char choice = State::cin();
      
      if (choice == 'b') {
        if (PLAYER.get_gold() < hero_price) {
          GAME_MESSAGE("Not enough gold!");
          State::shop();
          break;
        }
        
        if (PLAYER.free_pos() == 0) {
          GAME_MESSAGE("Squad is full (4/4)!");
          State::shop();
          break;
        }
        
        PLAYER.gold_m(hero_price);
        shop_heroes.erase(shop_heroes.begin() + (hero_index - 1));
        PLAYER.set(selected_hero);
        shop_heroes.push_back(new Hero());
        
        SPACE
        std::cout << "=        Hero purchased!         =\n";
        system("sleep 1");
      }
      
      SPACE
      State::shop();
      break;
    }
      
    default:{

      SPACE

      State::menu();
      break;}
  }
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

  SPACE

  State::menu();
};

void State::menu(){
  char input;
  std::cout<<
    "===============================(x)"<<"\n"
  <<"Shope            (1)   ==========="<<"\n"
  <<"Select a quest   (2)   ==========="<<"\n"
  <<"my squad         (3)   ==========="<<"\n"
  <<"(1/2/3)                ==========="<<"\n"
  <<"=================================="<<"\n";

input = State::cin();

  SPACE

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

  case 'x':
    SAD
    std::cout
      <<"=================================="<<"\n"
      <<"=======     ( ∎ ⌈⌉ ∎ )     ======="<<"\n"
      <<"==== -Bye plaer,i'll miss you ===="<<"\n";
    ANCOLORING
    SPACE
    break;

  default:
    ERROR_COLOR
    State::menu();
    break;
  }

  SETUP_BASE_COLOR
};




void State::quest_selection(){};
/*
int main(){

  Hero* s = new Hero();
  PLAYER.set(s);
  
  Hero* s2 = new Hero();
  PLAYER.set(s2);
  
  s2->lv_up(0);

  State::start_skrin();
}
*/