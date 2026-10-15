all:
	cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
	cmake --build build -j

run: all
	./build/laba33

bench: all
	./build/benchmarks/benchmark

test: all
	cd build && ctest --output-on-failure

clean:
	rm -rf build

.PHONY: all run bench test clean