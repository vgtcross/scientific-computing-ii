VPATH = ../src
SRC = ../src
CC = g++-16

main : main.o point2d.o bitmap.o geometry.o
	$(CC) -o main main.o point2d.o geometry.o bitmap.o

main.o : main.cpp point2d.hpp geometry.hpp bitmap.hpp
	$(CC) -std=c++26 -c $(SRC)/main.cpp
point2d.o : point2d.cpp point2d.hpp
	$(CC) -std=c++26 -c $(SRC)/point2d.cpp
bitmap.o : bitmap.cpp point2d.hpp bitmap.hpp geometry.hpp
	$(CC) -std=c++26 -c $(SRC)/bitmap.cpp
geometry.o : geometry.cpp point2d.hpp geometry.hpp
	$(CC) -std=c++26 -c $(SRC)/geometry.cpp

clean :
	rm main.o point2d.o bitmap.o geometry.o

clean-all :
	rm main.o point2d.o bitmap.o geometry.o main
