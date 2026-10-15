all:
	cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
	cmake --build build -j

run: all
	./build/smart_ptr_gui

test: all
	cd build && ctest --output-on-failure

clean:
	rm -rf build

.PHONY: all run test clean