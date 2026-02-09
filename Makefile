CXX      := g++
CXXFLAGS := -Wall -Wextra -std=c++17
LDFLAGS  := -lncurses

TARGET   := flashcard
SRCS     := main.cpp card.cpp
OBJS     := $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean

