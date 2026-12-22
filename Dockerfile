# C-- compiler: the same Linux toolchain on macOS (Intel or Apple Silicon),
# Linux and Windows/WSL. Debian bookworm ships Bison 3.8, Flex 2.6 and g++ 12.
#
#   docker build -t cmm-compiler .
#   docker run --rm -v "$PWD":/work cmm-compiler tests/valid/demo.cmm
#
# Easier: ./docker.sh (see the comments at the top of that script).

FROM debian:bookworm-slim

RUN apt-get update \
 && apt-get install -y --no-install-recommends g++ make flex bison \
 && rm -rf /var/lib/apt/lists/*

# build the compiler from source inside the image (never reuse a host binary)
WORKDIR /opt/cmm
COPY Makefile run_tests.sh ./
COPY src   ./src
COPY tests ./tests
RUN chmod +x run_tests.sh && make

ENV PATH=/opt/cmm:$PATH

# the host directory with the .cmm files is mounted here
WORKDIR /work
ENTRYPOINT ["compiler"]
