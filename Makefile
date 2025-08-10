CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET = test_referral_network
SOURCES = referral_network.cpp test_referral_network.cpp
HEADERS = referral_network.h

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

.PHONY: clean run

clean:
	rm -f $(TARGET)

run: $(TARGET)
	./$(TARGET)

debug: CXXFLAGS += -g -DDEBUG
debug: $(TARGET)

all: $(TARGET) 