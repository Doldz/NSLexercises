CXX      = mpicxx
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra
LIBS     = -larmadillo

all: genetic.exe


genetic.exe: genetic.o path.o population.o random.o
	$(CXX) $(CXXFLAGS) genetic.o path.o population.o random.o -o genetic.exe $(LIBS)
genetic.o: genetic.cpp path.h population.h random.h
	$(CXX) $(CXXFLAGS) -c genetic.cpp
path.o: path.cpp path.h
	$(CXX) $(CXXFLAGS) -c path.cpp
population.o: population.cpp population.h path.h random.h
	$(CXX) $(CXXFLAGS) -c population.cpp
random.o: random.cpp random.h
	$(CXX) $(CXXFLAGS) -c random.cpp

# Pulizia
clean:
	rm -f *.o genetic.exe seed.out
