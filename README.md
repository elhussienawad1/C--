# C-- (C Minus Minus) Compiler

A compiler for **C--**, a small C++-style language with classes and objects, built with
**Flex** and **Bison** for CMPN403 Languages and Compilers (Cairo University).

For a source file (`.cmm`) it reports lexical, syntax and semantic errors, and prints the
**quadruples** (intermediate code) and the **symbol table**.

## Team

| Member | ID |
|---|---|
| Elhussien Mohamed Awad | 1220226 |
| Ali Khaled Hamdy | 1220261 |
| Omar Ahmed Reda | 1220130 |
| Mohamed Tarek Abdelkhalek | 1220195 |

## Quick start with Docker (recommended: same on macOS, Linux and Windows/WSL)

You only need [Docker](https://docs.docker.com/get-docker/); no local Flex, Bison or g++.

```bash
./docker.sh test                     # build the image and run the whole test suite
./docker.sh tests/valid/demo.cmm     # compile a program
./docker.sh -t prog.cmm              # also print the token stream
./docker.sh -o out prog.cmm          # also write out/quads.txt, symbols.txt, errors.txt
./docker.sh shell                    # bash inside the container
```

The image (Debian, Bison 3.8, Flex 2.6, g++ 12) is rebuilt on every call. Docker's cache
makes that take about a second, and it picks up your edits to `src/` and `tests/`.
File paths are relative to the directory you run the script from.

## Building natively

Requires Flex, **Bison ≥ 3** and g++ (C++17).

```bash
# Ubuntu / Debian / WSL
sudo apt install flex bison g++ make
# macOS (the system Bison is 2.3, too old; the Makefile finds Homebrew's)
brew install flex bison

make                         # builds ./compiler
./compiler file.cmm          # errors + quadruples + symbol table
make test                    # runs every program under tests/
```

**GUI (optional):** `python3 gui/cmm_gui.py [file.cmm]`. It's a Tkinter front end that needs a
native `./compiler` (run `make` first).

## Example

```cpp
class Point {
public:
    int x; int y;
    Point(int a, int b) { x = a; y = b; }
    void move(int dx, int dy) { x += dx; y += dy; }
};

int main() {
    Point p(1, 2);
    p.move(3, 4);
    print(p.x);
    return 0;
}
```

## Project layout

```
src/lexer.l       lexical analyzer (Flex)
src/parser.y      grammar, syntax tree construction, syntax error recovery (Bison)
src/ast.h         syntax tree
src/symtab.*      symbol table (tree of scopes)
src/semantic.*    semantic analyzer + quadruple generator
src/main.cpp      compiler driver
tests/            valid, invalid (syntax), semantic and warning test programs
gui/cmm_gui.py    optional GUI
docs/report.md    project report: tokens, quadruples, classes, symbol table, errors
docs/language.md  language reference
```

The full description of the tokens, the quadruples and the semantic checks is in
[docs/report.md](docs/report.md).
