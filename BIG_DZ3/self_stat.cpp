#include"self_stat.h"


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

void Player_Stat::gold_m(int count){gold -= count;};