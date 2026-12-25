CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra

all: calculadora

calculadora: main.cpp calculadora.hpp
	$(CXX) $(CXXFLAGS) -o $@ main.cpp

testes: testes.cpp calculadora.hpp
	$(CXX) $(CXXFLAGS) -o $@ testes.cpp

test: testes
	./testes

clean:
	rm -f calculadora testes

.PHONY: all test clean
