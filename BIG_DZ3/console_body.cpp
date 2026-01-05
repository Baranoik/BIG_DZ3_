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
      
      PLAYER.get_squad(i)->print();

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
  Hero s;
  s.print();
  s.lv_up(0);
  s.print();

  Hero s4;
  s4.print();
  s4.lv_up(0);
  s4.print();  
  Hero s5;
  s5.print();
  s5.lv_up(0);
  s5.print();  
  Hero s6;
  s6.print();
  s6.lv_up(0);
  s6.print();

}
