BUILD_TYPE ?= debug

CONFIGURE = cmake --preset $(BUILD_TYPE)
BUILD = cmake --build --preset $(BUILD_TYPE)

.PHONY: configure build editor game clean

configure:
	$(CONFIGURE)

build:
	$(BUILD)

editor: build
	./build/$(BUILD_TYPE)/engine_editor

game: build
	./build/$(BUILD_TYPE)/game_runtime

clean:
	rm -rf build
