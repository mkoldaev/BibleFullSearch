CXX ?= c++
UNAME_S := $(shell uname -s)

COMMON_CXXFLAGS := -std=c++20 -O2 -Wall -Wextra -Wpedantic -pthread -Isrc
COMMON_LDFLAGS := -pthread

ifeq ($(UNAME_S),Darwin)
	# Frozen macOS build configuration (DO NOT MODIFY FOR UBUNTU)
	PLATFORM_NAME := macos
	PLATFORM_SRCS := src/tui/font_zoom_macos.cpp
	PLATFORM_CXXFLAGS := -DBIBLE_PLATFORM_MACOS=1
	PLATFORM_LDFLAGS :=
else
	# Separate Ubuntu / Linux build configuration
	PLATFORM_NAME := linux
	PLATFORM_SRCS := src/tui/font_zoom_linux.cpp
	PLATFORM_CXXFLAGS := -DBIBLE_PLATFORM_LINUX=1
	PLATFORM_LDFLAGS :=
endif

CXXFLAGS ?= $(COMMON_CXXFLAGS) $(PLATFORM_CXXFLAGS)
LDFLAGS ?= $(COMMON_LDFLAGS) $(PLATFORM_LDFLAGS)

CORE_SRCS := \
	src/data/bible_lang_data.cpp \
	src/text/utf8.cpp \
	src/text/word_wrap.cpp \
	src/state/app_state.cpp \
	src/search/ru_stemmer.cpp \
	src/search/search_engine.cpp \
	src/tui/terminal.cpp \
	$(PLATFORM_SRCS) \
	src/tui/input.cpp \
	src/tui/app.cpp

BUILD_DIR := build
CORE_OBJS := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(CORE_SRCS))
HEADERS := $(wildcard src/*.hpp src/*/*.hpp)

.PHONY: all macos linux info test clean

all: $(BUILD_DIR)/bible_search

macos:
	@$(MAKE) UNAME_S=Darwin all

linux:
	@$(MAKE) UNAME_S=Linux all

info:
	@echo "Platform: $(PLATFORM_NAME) (UNAME_S=$(UNAME_S))"
	@echo "Platform sources: $(PLATFORM_SRCS)"

$(BUILD_DIR)/%.o: %.cpp $(HEADERS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/bible_search: $(CORE_OBJS) $(BUILD_DIR)/src/main.o
	$(CXX) $(CXXFLAGS) $^ $(LDFLAGS) -o $@

$(BUILD_DIR)/test_core: $(CORE_OBJS) $(BUILD_DIR)/tests/test_core.o
	$(CXX) $(CXXFLAGS) $^ $(LDFLAGS) -o $@

test: $(BUILD_DIR)/bible_search $(BUILD_DIR)/test_core
	./$(BUILD_DIR)/test_core
	python3 tests/test_pty.py ./$(BUILD_DIR)/bible_search

clean:
	rm -rf $(BUILD_DIR)
