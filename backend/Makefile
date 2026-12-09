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

# Rebuild the portable browser module after changing decision.h.
WASM_CXX ?= clang++
.PHONY: wasm
wasm:
	$(WASM_CXX) --target=wasm32 -std=c++17 -Oz -ffp-contract=off -nostdlib \
		-Wl,--no-entry -Wl,--export=decide_for_browser -Wl,--strip-all \
		../web/decision.cpp -o ../frontend/assets/decision.wasm
