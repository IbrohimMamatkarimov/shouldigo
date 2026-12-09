CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2
WASM_CXX ?= clang++

SOURCES = $(wildcard src/*.cpp)
HEADERS = $(wildcard src/*.h)
APP = should_i_go
TEST = scoring_test

.PHONY: all run test wasm clean

all: $(APP)

$(APP): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $@

run: $(APP)
	./$(APP)

$(TEST): tests/scoring_test.cpp src/scoring.cpp src/lines.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -Isrc $(filter %.cpp,$^) -o $@

test: $(TEST)
	./$(TEST)

wasm:
	$(WASM_CXX) --target=wasm32 -std=c++17 -Oz -ffp-contract=off -nostdlib \
		-Wl,--no-entry -Wl,--export=decide_for_browser -Wl,--export=message_for_browser \
		-Wl,--export=message_count_for_browser -Wl,--export=case_for_browser -Wl,--strip-all \
		../web/decision.cpp src/lines.cpp -o ../frontend/assets/decision.wasm

clean:
	rm -f $(APP) $(TEST)
