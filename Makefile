CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wno-unused-function -Ibuild -Isrc
BISON    := bison
FLEX     := flex

TARGET   := compiler
BUILD    := build

all: $(TARGET)

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/parser.tab.c $(BUILD)/parser.tab.h: src/parser.y | $(BUILD)
	$(BISON) -d -Wall -Wcounterexamples -o $(BUILD)/parser.tab.c src/parser.y

$(BUILD)/lex.yy.c: src/lexer.l $(BUILD)/parser.tab.h | $(BUILD)
	$(FLEX) -o $(BUILD)/lex.yy.c src/lexer.l

$(TARGET): $(BUILD)/parser.tab.c $(BUILD)/lex.yy.c src/main.cpp
	$(CXX) $(CXXFLAGS) -x c++ $(BUILD)/parser.tab.c -x c++ $(BUILD)/lex.yy.c -x none src/main.cpp -o $@

test: $(TARGET)
	./run_tests.sh

clean:
	rm -rf $(BUILD) $(TARGET)

.PHONY: all test clean
