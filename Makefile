# Thin wrapper over CMakePresets.json - for people who reach for `make` first.
# Do NOT duplicate compiler flags here: the single source of truth stays in
# CMakeLists.txt + CMakePresets.json, otherwise the two drift apart silently.

PRESET ?= debug
BUILD  ?= build/$(PRESET)
JOBS   ?= $(shell nproc)

.DEFAULT_GOAL := build
.PHONY: help configure build test run asan release format check-elf clean

help:
	@echo "make build      configure + build        (PRESET=debug|release|asan)"
	@echo "make test       build, then run ctest"
	@echo "make run        build, then run ./build/<preset>/bin/app"
	@echo "make asan       build with AddressSanitizer + UBSan"
	@echo "make release    optimized build, warnings treated as errors"
	@echo "make format     run clang-format over all sources in place"
	@echo "make check-elf  assert the artifact is a native Linux ELF binary"
	@echo "make clean      remove the whole build/ tree"

configure:
	cmake --preset $(PRESET)

build: configure
	cmake --build --preset $(PRESET) -j $(JOBS)

test: build
	ctest --preset $(PRESET) --output-on-failure

run: build
	./$(BUILD)/bin/app

asan:
	cmake --preset asan
	cmake --build --preset asan -j $(JOBS)

release:
	cmake --preset release
	cmake --build --preset release -j $(JOBS)

format:
	find src include tests -type f \( -name '*.c' -o -name '*.h' \) -print0 | xargs -0 -r clang-format -i

check-elf: build
	@file $(BUILD)/bin/app | grep -q 'ELF.*GNU/Linux' \
		&& echo "OK: $(BUILD)/bin/app is a native Linux ELF binary" \
		|| { echo "FAIL: $(BUILD)/bin/app is not a Linux ELF binary"; exit 1; }

clean:
	rm -rf build