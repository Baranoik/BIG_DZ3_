#ifndef SELF_STAT_H_
#define SELF_STAT_H_


#include<iostream>
#include<vector>
#include"constans.h"
#include"entitys.h"


//                                                 стата игрока
//                                                 Singletone
//                                                 ├─ gold       :: get_gold(); gold_p(); gold_m()
//                                                 ├─ squad[4]   :: get_squad()
//                                                 ├─ player     :: get_player()
//                                                 ❘
//                                                 └─ Player_Stat()
//
//                                                 !! добавть матоды работы с squad
struct Player_Stat{
 private:

  int gold;
  Hero* squad[4];

  static Player_Stat* player;
  Player_Stat();

 public:

//                                                 gust getter
  int get_gold();

//                                                 возрощает члена
//                                                 просто номер (1-4)   
  Hero* get_squad(int number);

//                                                 увеличение количесва залота
  void gold_p(int count);

//                                                 уменьшение количесва залота
  void gold_m(int count);

  static Player_Stat& get_player();  

};

#define PLAYER Player_Stat::get_player()

#define MEMEBER_1 squad[0];
#define MEMEBER_2 squad[1];
#define MEMEBER_3 squad[2];
#define MEMEBER_4 squad[3];

#endif //#endif //CONSOLE_BODY_H_ 