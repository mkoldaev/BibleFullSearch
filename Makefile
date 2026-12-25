CXX ?= c++
CXXFLAGS ?= -std=c++20 -O2 -Wall -Wextra -Wpedantic -pthread -Isrc
LDFLAGS ?= -pthread

CORE_SRCS := \
	src/data/bible_ru_data.cpp \
	src/text/utf8.cpp \
	src/text/word_wrap.cpp \
	src/state/app_state.cpp \
	src/search/ru_stemmer.cpp \
	src/search/search_engine.cpp \
	src/tui/terminal.cpp \
	src/tui/font_zoom.cpp \
	src/tui/input.cpp \
	src/tui/app.cpp

BUILD_DIR := build
CORE_OBJS := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(CORE_SRCS))
HEADERS := $(wildcard src/*.hpp src/*/*.hpp)

.PHONY: all test clean

all: $(BUILD_DIR)/bible_search

$(BUILD_DIR)/%.o: %.cpp $(HEADERS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/bible_search: $(CORE_OBJS) $(BUILD_DIR)/src/main.o
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/test_core: $(CORE_OBJS) $(BUILD_DIR)/tests/test_core.o
	$(CXX) $(CXXFLAGS) $^ -o $@

test: $(BUILD_DIR)/bible_search $(BUILD_DIR)/test_core
	./$(BUILD_DIR)/test_core
	python3 tests/test_pty.py ./$(BUILD_DIR)/bible_search

clean:
	rm -rf $(BUILD_DIR)
