#include"self_stat.h"
#include"output_config.h"

//=================================================
//                                        Singltone

Player_Stat& Player_Stat::get_player() {
  static Player_Stat player;
  return player;
};

//=================================================
//                                      конструктор

Player_Stat::Player_Stat(){
  gold = BASE_GOLD;
  for(int i = 0; i < SQUAD_SIZE; i++) {squad[i] = nullptr;}
};

//=================================================
//                                          Getters

int Player_Stat::get_gold(){return gold;};

Hero* Player_Stat::get_squad(int count){
  if (count <= SQUAD_SIZE){return squad[count - 1];}
  else{ERROR("GET_SQUAD() INVALID INPUT");}
};

//=================================================
//                                           Others

void Player_Stat::gold_p(int count){gold += count;};

void Player_Stat::gold_m(int count){gold -= count; if (gold < 0){gold = 0;}};

void Player_Stat::replace(int member_position, int new_position) {
  
  if (member_position < 1 || member_position > SQUAD_SIZE || 
    new_position < 1 || new_position > SQUAD_SIZE ||
    member_position == new_position) {
    ERROR("REPLACE(): INCORRECT POSITION");
    return;
  }
        
  Hero* moving_member = std::move(squad[member_position - 1]);
        
  if (member_position < new_position) {

    for (int i = member_position - 1; i < new_position - 1; ++i) {
      squad[i] = std::move(squad[i + 1]);
      }
  }
  else {
    for (int i = member_position - 1; i > new_position - 1; --i) {
      squad[i] = std::move(squad[i - 1]);
    }
  }
        
  squad[new_position - 1] = std::move(moving_member);
};

