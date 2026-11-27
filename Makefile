# Thin wrapper around CMake. Executables end up in build/.
BUILD_DIR := build

.PHONY: all configure run-compare run-fibonacci clean

all: configure
	cmake --build $(BUILD_DIR)

configure:
	cmake -S . -B $(BUILD_DIR)

run-compare: all
	./$(BUILD_DIR)/compare

run-fibonacci: all
	./$(BUILD_DIR)/fibonacci

clean:
	rm -rf $(BUILD_DIR)
