all:
	g++ myself.cpp -o myself `sdl2-config --cflags --libs`
