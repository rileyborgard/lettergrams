all: lettergrams

lettergrams: lettergrams.cpp
	g++ -std=c++20 -Wall -Wfatal-errors -o ./lettergrams lettergrams.cpp
