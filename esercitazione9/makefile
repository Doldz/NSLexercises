
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra
LIBS     = -larmadillo

all: genetic.exe


genetic.exe: genetic.o path.o population.o random.o
	g++ $(CXXFLAGS) genetic.o path.o population.o random.o -o genetic.exe $(LIBS)
genetic.o: genetic.cpp path.h population.h random.h
	g++ $(CXXFLAGS) -c genetic.cpp
path.o: path.cpp path.h
	g++ $(CXXFLAGS) -c path.cpp
population.o: population.cpp population.h path.h random.h
	g++ $(CXXFLAGS) -c population.cpp
random.o: random.cpp random.h
	g++ $(CXXFLAGS) -c random.cpp

# Pulizia
clean:
	rm -f *.o genetic.exe seed.out
