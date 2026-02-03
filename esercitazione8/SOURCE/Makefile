CC = g++


all: main_es1.exe main_es2.exe

main_es1.exe : main_es1.o random.o metropolis.o 
	$(CC) random.o main_es1.o metropolis.o -o main_es1.exe 
main_es2.exe : main_es2.o random.o metropolis.o annealing.o
	$(CC) random.o main_es2.o metropolis.o annealing.o -o main_es2.exe 
main_es1.o: main_es1.cpp
	$(CC) -c main_es1.cpp -o main_es1.o
main_es2.o: main_es2.cpp
	$(CC) -c main_es2.cpp -o main_es2.o
metropolis.o : metropolis.cpp metropolis.h
	$(CC) -c metropolis.cpp -o metropolis.o 
annealing.o: annealing.cpp annealing.h
	$(CC) -c annealing.cpp -o annealing.o 
random.o : random.cpp random.h
	$(CC) -c random.cpp -o random.o 
clean :
	rm *.o *.exe seed.out
