#ifndef SELF_STAT_H_
#define SELF_STAT_H_


#include<iostream>
#include<vector>
#include"constans.h"
#include"entitys.h"


//                                                 структура для хранения и взаимадействия с 
//                                                 персональными данными играка (Singletone)
//                                                 ├─ gold       :: get_gold(); gold_p(); gold_m()
//                                                 ├─ squad[4]   :: get_squad()
//                                                 ❘  ├─ set()    
//                                                 ❘  ├─ replace()
//                                                 ❘  ├─ remove()        
//                                                 ❘  └─ free_pos()
//                                                 ├─ player     :: get_player()
//                                                 ❘
//                                                 └─ Player_Stat()
struct Player_Stat{
 private:

  int gold;
  Hero* squad[SQUAD_SIZE];

  static Player_Stat* player;
  Player_Stat();

  Player_Stat(const Player_Stat&) = delete;
  Player_Stat& operator=(const Player_Stat&) = delete;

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




  int free_pos() const {
    for (int i = 0; i < 4; ++i) {
       if (squad[i] == nullptr) {return i + 1;}
    }
    return 0;
  };

  bool set(Hero* new_member) {

    if (new_member == nullptr){return 0;}
    int free_position = free_pos();
    if (free_position == 0) {return 0;}
        
    squad[free_position - 1] = std::move(new_member);
    return 1;
  }



  void replace(int member_position, int new_position);

  Hero* remove(int position) {
    if (position < 1 || position > 4) {
      return nullptr;
    }
    Hero* removed = std::move(squad[position - 1]);
    squad[position - 1] = nullptr;
    return removed;
  }

  static Player_Stat& get_player();  

};

#define PLAYER Player_Stat::get_player()

#define MEMEBER_1 squad[0];
#define MEMEBER_2 squad[1];
#define MEMEBER_3 squad[2];
#define MEMEBER_4 squad[3];

#endif //#endif //CONSOLE_BODY_H_ 