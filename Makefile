.PHONY: build run clean debug deploy

# Always build with debug symbols for dev
build:
	cmake -S . -B build/ -DCMAKE_BUILD_TYPE=Debug
	make -C build/

run: build
	./build/bin/CythonRest

# Debug from CLI (optional — IDE handles this for integrated debugging)
debug: build
	gdb ./build/bin/CythonRest

clean:
	rm -rf build/

deploy: clean
	cmake -S . -B build/
	make -C build/
	