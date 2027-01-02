# 分数计算器 Makefile
CXX      := g++
CXXFLAGS := -std=c++17 -O2
TARGET   := out

SRCS := src/main.cpp src/Franction.cpp
OBJS := $(SRCS:.cpp=.o)
HDRS := src/Franction.h src/FranctionCalculator.h src/InvalidInput.h

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

src/%.o: src/%.cpp $(HDRS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: run clean
