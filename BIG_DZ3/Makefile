BIG_DZ3: entitys.o console_body.o self_stat.o enemy_config.o quest_config.o quest_dungeon.o role_config.o room_config.o room_generator.o batle.o main.o
	g++ entitys.o console_body.o self_stat.o enemy_config.o quest_config.o quest_dungeon.o role_config.o room_config.o room_generator.o batle.o main.o -o BIG_DZ3

entitys.o: entitys.cpp entitys.h constans.h entitys_config.h output_config.h role_config.h enemy_config.h
	g++ -c entitys.cpp

console_body.o: console_body.cpp console_body.h constans.h entitys.h self_stat.h output_config.h quest_config.h quest_dungeon.h
	g++ -c console_body.cpp

self_stat.o: self_stat.cpp self_stat.h constans.h entitys.h output_config.h
	g++ -c self_stat.cpp

enemy_config.o: enemy_config.cpp enemy_config.h entitys_config.h
	g++ -c enemy_config.cpp

quest_config.o: quest_config.cpp quest_config.h constans.h
	g++ -c quest_config.cpp

quest_dungeon.o: quest_dungeon.cpp quest_dungeon.h quest_config.h room_generator.h batle.h console_body.h entitys.h
	g++ -c quest_dungeon.cpp

role_config.o: role_config.cpp role_config.h entitys_config.h
	g++ -c role_config.cpp

room_config.o: room_config.cpp room_config.h constans.h entitys.h
	g++ -c room_config.cpp

room_generator.o: room_generator.cpp room_generator.h room_config.h constans.h entitys.h output_config.h batle.h
	g++ -c room_generator.cpp

batle.o: batle.cpp batle.h constans.h output_config.h entitys.h console_body.h self_stat.h
	g++ -c batle.cpp

main.o: main.cpp constans.h entitys.h console_body.h self_stat.h batle.h room_generator.h quest_config.h quest_dungeon.h
	g++ -c main.cpp

clean:
	rm -f *.o BIG_DZ3

run: BIG_DZ3
	./BIG_DZ3