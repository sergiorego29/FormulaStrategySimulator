CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2
INCLUDES := -I include

TARGET  := race_strategy_game
SRCS    := src/main.cpp src/race_manager.cpp src/race_car.cpp src/ui.cpp \
           src/track.cpp src/tyre_model.cpp src/power_unit.cpp

OBJS    := $(patsubst src/%.cpp,%.o,$(SRCS))

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c -o $@ $<

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
