#ifndef SELF_STAT_H_
#define SELF_STAT_H_


#include<iostream>
#include<vector>
#include"constans.h"
#include"entitys.h"


//                                                 стата игрока
//                                                 Singletone
struct Player_Stat{
 private:

  static Player_Stat* player;

  Player_Stat();

 public:

  int gold;

  Hero* squad[4];

  static Player_Stat& get_player();  

};

#define PLAYER Player_Stat::get_player()

#define MEMEBER_1 squad[0];
#define MEMEBER_2 squad[1];
#define MEMEBER_3 squad[2];
#define MEMEBER_4 squad[3];

#endif //#endif //CONSOLE_BODY_H_ 