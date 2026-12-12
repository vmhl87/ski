all:
	g++ -std=c++20 main.cpp -o run -O2
	./run

debug:
	g++ -std=c++20 main.cpp -o run -g
	gdb run
