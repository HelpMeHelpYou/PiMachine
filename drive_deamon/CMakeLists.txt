cmake_minimum_required(VERSION 2.8)


add_executable(pirobocar main.cpp)	

add_dependencies(pirobocar bcm2835)                               
