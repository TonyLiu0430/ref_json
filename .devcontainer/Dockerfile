FROM ubuntu:24.04 AS builder

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates \
    git \
    cmake \
    ninja-build \
    python3 \
    g++ \
    zlib1g-dev \
    libtinfo-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /work

RUN git clone --depth 1 -b p2996 https://github.com/bloomberg/clang-p2996.git llvm-project

RUN cmake -G "Ninja" \
          -B llvm-project/build \
          -S llvm-project/llvm \
          -DCMAKE_BUILD_TYPE=Release \
          -DLLVM_ENABLE_PROJECTS="clang" \
          -DLLVM_TARGETS_TO_BUILD="X86" \
          -DCMAKE_INSTALL_PREFIX=/work/install && \
    cmake --build llvm-project/build && \
    cmake --install llvm-project/build


FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    libtinfo6 \
    zlib1g \
    sudo \
    g++-14 \
    git \
    ca-certificates \
    && rm -rf /var/lib/apt/lists/*

RUN update-ca-certificates


COPY --from=builder /work/install /usr/local/clang-p2996

ENV PATH="/usr/local/clang-p2996/bin:${PATH}"

WORKDIR /workspace