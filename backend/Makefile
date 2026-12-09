CXX      = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
SRC      = $(wildcard src/*.cpp)
APP      = should_i_go

$(APP): $(SRC) $(wildcard src/*.h)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(APP)

run: $(APP)
	./$(APP)

clean:
	rm -f $(APP)

.PHONY: run clean
