.PHONY: build run test clean

build:
	cmake -S . -B build -G Ninja
	cmake --build build

# make run: the demo scene. make run SCENE=path/to/set.json: that scene, saved as image.png.
run: build
	./build/raytracer $(SCENE)

test: build
	ctest --test-dir build --output-on-failure

clean:
	rm -rf build
