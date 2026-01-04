BIG_DZ3: entitys.o config.o console_body.o self_stat.o
	g++ entitys.o config.o console_body.o self_stat.o -o BIG_DZ3

entitys.o: entitys.cpp entitys.h constans.h config.h
	g++ -c entitys.cpp

config.o: config.cpp config.h
	g++ -c config.cpp

console_body.o: console_body.cpp console_body.h constans.h entitys.h self_stat.h
	g++ -c console_body.cpp

self_stat.o: self_stat.cpp self_stat.h constans.h entitys.h
	g++ -c self_stat.cpp

clean:
	rm -f *.o BIG_DZ3

run: BIG_DZ3
	./BIG_DZ3