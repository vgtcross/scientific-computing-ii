VPATH = ../src
SRC = ../src

main : main.o point2d.o bitmap.o
	g++-16 -o main main.o point2d.o bitmap.o

main.o : main.cpp
	g++-16 -std=c++26 -c $(SRC)/main.cpp
point2d.o : point2d.cpp point2d.hpp
	g++-16 -std=c++26 -c $(SRC)/point2d.cpp
bitmap.o : bitmap.cpp bitmap.hpp
	g++-16 -std=c++26 -c $(SRC)/bitmap.cpp

clean :
	rm main.o point2d.o bitmap.o

clean-all : 
	rm main.o point2d.o bitmap.o main
