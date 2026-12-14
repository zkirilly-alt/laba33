BUILD_DIR := build-local

all:
	cmake -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Release -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
	cmake --build $(BUILD_DIR) --parallel

run: all
	./$(BUILD_DIR)/laba33

bench: all
	./$(BUILD_DIR)/benchmarks/benchmark

test: all
	cd $(BUILD_DIR) && ctest --output-on-failure

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all run bench test clean
