CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wno-unused-function -Ibuild -Isrc
FLEX     := flex

# Bison 3 is required (%empty, %precedence, parse.error verbose).
# macOS ships Bison 2.3 in /usr/bin, so prefer Homebrew's when present.
BISON    := $(firstword $(wildcard /opt/homebrew/opt/bison/bin/bison /usr/local/opt/bison/bin/bison) bison)

TARGET   := compiler
BUILD    := build
SRCS     := src/main.cpp src/semantic.cpp src/symtab.cpp
HDRS     := src/ast.h src/semantic.h src/symtab.h

all: $(TARGET)

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/parser.tab.c $(BUILD)/parser.tab.h: src/parser.y src/ast.h | $(BUILD)
	$(BISON) -d -Wall -Wcounterexamples -o $(BUILD)/parser.tab.c src/parser.y

$(BUILD)/lex.yy.c: src/lexer.l $(BUILD)/parser.tab.h | $(BUILD)
	$(FLEX) -o $(BUILD)/lex.yy.c src/lexer.l

$(TARGET): $(BUILD)/parser.tab.c $(BUILD)/lex.yy.c $(SRCS) $(HDRS)
	$(CXX) $(CXXFLAGS) -x c++ $(BUILD)/parser.tab.c -x c++ $(BUILD)/lex.yy.c -x none $(SRCS) -o $@

test: $(TARGET)
	./run_tests.sh

clean:
	rm -rf $(BUILD) $(TARGET)

.PHONY: all test clean
