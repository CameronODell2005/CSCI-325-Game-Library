CXX = g++
CXXFLAGS = -Wall -std=c++11

all: library

library: main.o library.o
	$(CXX) $(CXXFLAGS) -o library main.o library.o

main.o: main.cpp library.h
	$(CXX) $(CXXFLAGS) -c main.cpp

library.o: library.cpp library.h game.h
	$(CXX) $(CXXFLAGS) -c library.cpp

clean:
	rm -f *.o library