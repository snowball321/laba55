.PHONY: all test clean
all: lab-cpp lab-go

lab-cpp: cpp/main.cpp cpp/plate.cpp cpp/plate.h
	$(CXX) -std=c++17 -Wall -Wextra -pedantic cpp/*.cpp -o $@

lab-go: go/main.go go/plate.go go/go.mod
	cd go && go build -o ../lab-go .

test: all
	sh test.sh

clean:
	rm -f lab-cpp lab-go
