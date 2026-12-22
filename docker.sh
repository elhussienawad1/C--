#!/usr/bin/env bash
# Build and run the C-- compiler in Docker, so macOS and Linux get the
# exact same toolchain (no local flex/bison/g++ needed, only Docker).
#
#   ./docker.sh build                     build the image (also done automatically)
#   ./docker.sh test                      run the whole test suite
#   ./docker.sh tests/valid/demo.cmm      compile a file (any compiler options work:
#   ./docker.sh -t prog.cmm                 -t token dump, -o outdir)
#   ./docker.sh shell                     bash inside the container
#
# The image is rebuilt on every call; Docker's cache makes this take about a
# second when nothing changed, and picks up edits to src/ and tests/.
# File paths are relative to the directory you run the script from.
set -e

IMAGE=cmm-compiler
HERE="$PWD"                         # caller's directory, mounted at /work
ROOT="$(cd "$(dirname "$0")" && pwd)"

build() { docker build -q -t "$IMAGE" "$ROOT" > /dev/null; }
run()   { docker run --rm --user "$(id -u):$(id -g)" -v "$HERE":/work "$@"; }

case "$1" in
    build)       docker build -t "$IMAGE" "$ROOT" ;;
    test)        build; run --entrypoint /opt/cmm/run_tests.sh "$IMAGE" ;;
    shell)       build; run -it --entrypoint bash "$IMAGE" ;;
    ""|-h|--help) sed -n '2,13p' "$0" | sed 's/^# \{0,1\}//' ;;
    *)           build; run "$IMAGE" "$@" ;;
esac
