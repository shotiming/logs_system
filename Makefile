CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude
LDFLAGS = -lmysqlclient

TARGET = robot_arm_log_system

SRC = src/main.cpp \
      src/sensor_simulator.cpp \
      src/log_processor.cpp \
      src/parser.cpp \
      src/database.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
