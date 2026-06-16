CXX = g++
CXXFLAGS = -Wall -g

BST: main.cpp BST.h
	$(CXX) $(CXXFLAGS) main.cpp BST.h -o main

BST.o: BST.h
	$(CXX) $(CXXFLAGS) -c BST.h

run:
	./main

val:
	valgrind ./main