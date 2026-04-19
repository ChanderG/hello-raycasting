all:
	g++ --std=c++20 main.cpp -o main -lSDL2

clang:
	clang++ -std=c++20 -Wvla-cxx-extension main.cpp -o main -lSDL2

openmp:
	g++ --std=c++20 main.cpp -o main -lSDL2 -fopenmp
