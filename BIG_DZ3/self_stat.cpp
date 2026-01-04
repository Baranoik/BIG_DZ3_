#include"self_stat.h"

Player_Stat& Player_Stat::get_player() {
  static Player_Stat player;
  return player;
};

Player_Stat::Player_Stat(){
  gold = 200;
  for(int i = 0; i < SQUAD_SIZE; i++) {squad[i] = nullptr;}
};