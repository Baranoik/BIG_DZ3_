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
  gold_str.insert(0, OUTPUT_WIDTH - (LENGHT_OF_MAX_PLAER_GOLD_STR + GOLD_OUTPUT_CRUTCH),'=');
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
  std::cout<< "Press 'i' + number info       ====\n";
  std::cout<< "Press 'f' + number to remove  ====\n";
  std::cout<< "= Press any other key to return  =\n";
  std::cout<< "==================================\n";
  
  char input_char = State::cin();
  
  switch (input_char) {
    case HEAL_CHOISE: {
    
      char number_char = State::cin();
      
      if (PLAYER.get_gold() < HEAL_PRICE) {
        GAME_MESSAGE("Soory you have not enough gold !");
        State::self_review();
        break;
      }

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
      
      Hero* hero = PLAYER.get_squad(hero_num);
      
      PLAYER.gold_m(HEAL_PRICE);
      hero->pure_heal();
      
      std::cout << "======== Hero fully healed! ========\n";

      system("sleep 1");
      
      if (PLAYER.get_gold() < HEAL_PRICE){
        for(int i = 1; i < SQUAD_SIZE; i++){
          if(!(PLAYER.get_squad(i)->get_curent_hp() > 0)){PLAYER.remove(i);}
        }
      }

      State::self_review();
      break;
    }
      
    case REPLACE_CHOISE: {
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
    
    case INFO_CHOISE: {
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
  
    case REMUVE_CHOISE: {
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
      return;
      break;}
  }
};

bool Stroge_flag = 1;

void State::shop() {
  SETUP_BASE_COLOR
  static std::vector<Hero*> shop_heroes;
  
  if (Stroge_flag) {
    for (auto hero : shop_heroes) {
      delete hero;
    }
    shop_heroes.clear();
    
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
  gold_str.insert(0, OUTPUT_WIDTH - (LENGHT_OF_MAX_PLAER_GOLD_STR + GOLD_OUTPUT_CRUTCH),'=');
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
            << "Press 'i' + number - info     ====\n"
            << "= Press any other key to return  =\n";
  
  char input = State::cin();
  
  SETUP_BASE_COLOR

  switch (input) {
    case BUY_CHOISE: {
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
      
      if (hero_index - 1 >= static_cast<int>(shop_heroes.size())) {
        GAME_MESSAGE("Hero not found !");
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
      
    case SWAP_CHOISE: {
      if (PLAYER.get_gold() >= SWAP_PRICE) {
        PLAYER.gold_m(SWAP_PRICE);
        
        for (auto hero : shop_heroes) {
          delete hero;
        }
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
      break;
    }
    
    case INFO_CHOISE: {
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
      
      if (hero_index - 1 >= static_cast<int>(shop_heroes.size())) {
        GAME_MESSAGE("Hero not found !");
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
        Hero* new_hero = new Hero();
        shop_heroes.push_back(new_hero);
        
        SPACE
        std::cout << "=        Hero purchased!         =\n";
        system("sleep 1");
      }
      
      SPACE
      State::shop();
      break;
    }
      
    default: {
      SPACE
      return;
      break;
    }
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


void State::menu() {
  while (true) {
    if (PLAYER.get_gold() < HEAL_PRICE) {
      for(int i = 1; i <= SQUAD_SIZE; i++) {
        Hero* hero = PLAYER.get_squad(i);
        if (hero != nullptr && hero->get_curent_hp() <= 0) {
          PLAYER.remove(i);
        }
      }
    }

    if(State::check_game_over()){
      game_over_screen();
    }


    SETUP_BASE_COLOR;
    std::cout <<
      "===============================(x)" << "\n"
      << "Shope            (1)   ===========" << "\n"
      << "Select a quest   (2)   ===========" << "\n"
      << "my squad         (3)   ===========" << "\n"
      << "(1/2/3)                ===========" << "\n"
      << "==================================" << "\n";

    char input = State::cin();
    SPACE;

    switch (input) {
      case SHOP_CHOISE: {
        shop();
        break;
      }
        
      case SELECT_A_QUEST_CHOISE: {
        quest_selection();
        break;
      }
        
      case MY_SQUAD_CHOISE: {
        self_review();
        break;
      }
        
      case GAME_EXIT_CHOISE: {
        SAD;
        std::cout
          << "==================================" << "\n"
          << "=======      ∵▛ ^^ ▜∵      =======" << "\n"
          << "==== -Bye plaer,i'll miss you ====" << "\n";
        ANCOLORING;
        SPACE;
        return;
      }
        
      default: {
        ERROR_COLOR;
        std::cout << "===== Invalid choice! =====\n";
        SETUP_BASE_COLOR;
        system("sleep 1");
        SPACE;
        break;
      }
    }
  }

}

bool State::check_game_over() {
  bool have_hero = false;
  bool can_buy_new = false;
  for(int i = 0; i < SQUAD_SIZE; i++){
    if(PLAYER.get_squad(i) != nullptr ) {have_hero = true;}
  }
  if (PLAYER.get_gold() >= HEAL_PRICE) {
    have_hero = true;
  }
  if (PLAYER.get_gold() >= BASE_HER0_PRICE) {
    can_buy_new = true;
  }
  
  return !have_hero && !can_buy_new;
}

void State::game_over_screen() {
    SAD;
    std::cout << "\n==================================\n";
    std::cout << "===         GAME OVER          ===\n";
    std::cout << "==================================\n";
    std::cout << "No heroes left and no gold...    =\n";
    std::cout << "Your adventure ends here.        =\n";
    std::cout << "==================================\n";
    std::cout << "Press any key to exit...         =\n";
    std::cout << "==================================\n";
    
    State::cin();
    exit(0);
}

bool State::check_victory() {
    static bool final_boss_defeated = false;
    return final_boss_defeated;
}

void State::final_victory() {
    SETUP_BASE_COLOR;
    std::cout << "\n==================================\n";
    std::cout << "===        VICTORY!            ===\n";
    std::cout << "==================================\n";
    std::cout << "You have defeated the dragon!    =\n";
    std::cout << "The kingdom is saved!            =\n";
    std::cout << "==================================\n";
    std::cout << "Thank you for playing!           =\n";
    std::cout << "Press any key to exit...         =\n";
    std::cout << "==================================\n";
    
    State::cin();
    exit(0);
}

void State::start_quest(QuestType type) {
  QuestConfigs configs;
  const QuestConfig& config = configs.get_config(static_cast<int>(type));
  
  SETUP_BASE_COLOR;
  std::cout << "\n==================================\n";
  std::cout << "Starting: " << config.name << "\n";
  std::cout << config.description << "\n";
  std::cout << "Rooms: " << config.room_count << "\n";
  std::cout << "Reward: " << config.full_gold_reward << " gold\n";
  std::cout << "==================================\n";
  
  SPACE
  SAD
  std::cout << "== ♪ ♫ ♬ ♩ ♪ ♫ ♬ ♩ ♪ ♫ ♬ ♩ ♪ ♫ ♬ ==\n";
  system("sleep 3");
  SETUP_BASE_COLOR
  QuestDungeon dungeon(type);
  char result = dungeon.run();
  
  process_quest_reward(type, result);
}

void State::process_quest_reward(QuestType type, char result) {
  QuestConfigs configs;
  const QuestConfig& config = configs.get_config(static_cast<int>(type));
  
  SETUP_BASE_COLOR;
  std::cout << "\n==================================\n";
  std::cout << "===       QUEST COMPLETE!      ===\n";
  
  switch(result) {    
    case 'w': {
      int reward = config.full_gold_reward;
      PLAYER.gold_p(reward);
      QuestConfigs::mark_quest_completed(); 

      std::cout << "Full reward: " << reward << " gold\n";
      
      if (config.is_final_boss) {
        final_victory();
        return;
      }
      break;
    }
    
    case 'g': {
      int reward = config.full_gold_reward * config.partial_gold_mult / 100;
      PLAYER.gold_p(reward);
      std::cout << "Partial reward: " << reward << " gold\n";
      break;
    }
    
    default: {
      std::cout << "No reward - defeat!\n";
      break;
    }
  }
  Stroge_flag = 1;
  
  std::cout << "Press any key to continue...\n";
  std::cout << "==================================\n";
  State::cin();
  return;
}

void State::quest_selection() {
  //                                                 проверка поражения
  if (check_game_over()) {
    game_over_screen();
    return;
  }
  
  //                                                 проверка победы
  if (check_victory()) {
    final_victory();
    return;
  }
  
  SETUP_BASE_COLOR;
  
  //                                                 заголовок меню квестов
  std::cout << "==================================\n";
  std::cout << "===          QUESTS            ===\n";
  
  //                                                 информация о прогрессе
  std::string progress = "Completed: " + 
                        std::to_string(QuestConfigs::get_completed_count()) + " ";
  progress.resize(OUTPUT_WIDTH, '=');
  std::cout << progress << "\n";
  
  std::cout << "==================================\n\n";
  
  QuestConfigs configs;
  int available_count = 0;
  
  for (int i = 0; i < configs.get_quest_count(); i++) {
    const QuestConfig& quest = configs.get_config(i);
    bool is_available = configs.is_quest_available(i);
    
    std::string line;
    
    if (is_available) {
    line = "▶ [" + std::to_string(available_count + 1) + "] ";
    available_count++;
    } else {
    line = "▷ [ ] ";
    }
    
    line += quest.name + " - ";
    line += std::to_string(quest.room_count) + " rooms, ";
    line += std::to_string(quest.full_gold_reward) + "g";
    
    if (!is_available) {
    line += " (need " + std::to_string(quest.unlock_requirement) + 
    " completed)";
    }
    
    if (quest.is_final_boss) {
    line += " [FINAL]";
    }
    
    line += " ";
    if (line.length() < OUTPUT_WIDTH) {
    line.resize(OUTPUT_WIDTH, '=');
    } else {
    line = line.substr(0, OUTPUT_WIDTH - 3) + "...";
    }
    
    std::cout << line << "\n";
  }
  
  std::cout << "\n==================================\n";
  
  if (available_count > 0) {
    std::cout << "Choose quest (1-" << available_count << ")\n";
  } else {
    std::cout << "No quests available!\n";
  }
  
  std::cout << "Press any to return to menu\n";
  std::cout << "==================================\n";
  
  char choice = State::cin();

  
  if (choice >= '1' && choice <= '9') {
    int quest_index = choice - '1';
    
    int available_index = 0;
    for (int i = 0; i < configs.get_quest_count(); i++) {
      if (configs.is_quest_available(i)) {
        if (available_index == quest_index) {
          start_quest(static_cast<QuestType>(i));
          for(int i = 1; i < SQUAD_SIZE; i ++){
            int give_lv = 1;
            if (PLAYER.get_squad(i) != nullptr){
              PLAYER.get_squad(i)->mana_restor();
              if (i == give_lv){
                if (PLAYER.get_squad(i)->get_curent_hp() > 0){PLAYER.get_squad(i)->lv_up(0);}
                else{give_lv + 1;}
              }
            }
          }
          return;
        }

        available_index++;
      }
    }
  }
  else{
    SPACE
    return;
  }
  
}