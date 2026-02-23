CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -O2
OBJS = main.o Tape.o Ant.o PatternAnt.o Simulator.o
TARGET = langton2

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cc Tape.h Simulator.h PatternAnt.h Ant.h
	$(CXX) $(CXXFLAGS) -c main.cc

Tape.o: Tape.cc Tape.h
	$(CXX) $(CXXFLAGS) -c Tape.cc

Ant.o: Ant.cc Ant.h
	$(CXX) $(CXXFLAGS) -c Ant.cc

PatternAnt.o: PatternAnt.cc PatternAnt.h Ant.h Tape.h
	$(CXX) $(CXXFLAGS) -c PatternAnt.cc

Simulator.o: Simulator.cc Simulator.h Tape.h Ant.h PatternAnt.h
	$(CXX) $(CXXFLAGS) -c Simulator.cc

clean:
	rm -f $(OBJS) $(TARGET)