BIG_DZ3: entitys.o config.o
	g++ entitys.o config.o -o BIG_DZ3

entitys.o: entitys.cpp entitys.h constans.h config.h
	g++ -c entitys.cpp

config.o: config.cpp config.h
	g++ -c config.cpp

clean:
	rm -f *.o BIG_DZ3

run: BIG_DZ3
	./BIG_DZ3