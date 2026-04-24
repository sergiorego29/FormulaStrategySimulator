CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2

TARGET  := race_strategy_game
SRCS    := main.cpp race_manager.cpp race_car.cpp ui.cpp \
           track.cpp tyre_model.cpp power_unit.cpp

OBJS    := $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
