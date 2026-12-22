FROM debian:bookworm

RUN apt-get update && apt-get install -y \
    git \
    wget \
    cmake \
    stlink-tools \
    ca-certificates \
    libhidapi-dev \
    libusb-1.0-0-dev \
    make \
    automake \
    pkg-config \
    libjim-dev \
    tclsh \
    telnet \
    ninja-build \
    build-essential \
    openocd \
    qemu-system-arm \
    python3 \
    python3-pip \
    python3-pytest \
    python3-pexpect \
    python3-cbor \
    python3-cbor2 \
    python3-cryptography \
    python3-intelhex \
    python3-click \
    python3-serial \
    netcat-openbsd \
    minicom \
    clang-tidy \
    clang-format \
    clangd \
    graphviz


# Install arm-none-eabi compiler
ARG TARGETARCH
RUN if [ "$TARGETARCH" = "amd64" ]; then \
        ARCH="x64"; \
    elif [ "$TARGETARCH" = "arm64" ]; then \
        ARCH="arm64"; \
    else \
        echo "Unsupported architecture: $TARGETARCH" && exit 1; \
    fi && \
    wget https://github.com/xpack-dev-tools/arm-none-eabi-gcc-xpack/releases/download/v13.2.1-1.1/xpack-arm-none-eabi-gcc-13.2.1-1.1-linux-${ARCH}.tar.gz \
    && tar xf xpack-arm-none-eabi-gcc-13.2.1-1.1-linux-${ARCH}.tar.gz \
    && cp -rf xpack-arm-none-eabi-gcc-13.2.1-1.1/* /usr/local/ \
    && rm -rf xpack-arm-none-eabi-gcc-13.2.1-1.1*

RUN pip3 install  --no-cache-dir --break-system-packages -r https://raw.githubusercontent.com/mcu-tools/mcuboot/main/scripts/requirements.txt

RUN git clone --depth 1 --branch v1.15.2 https://github.com/google/googletest.git /tmp/googletest && \
    cmake -S /tmp/googletest -B /tmp/googletest/build -DCMAKE_BUILD_TYPE=Release && \
    cmake --build /tmp/googletest/build -j"$(nproc)" && \
    cmake --install /tmp/googletest/build && \
    rm -rf /tmp/googletest

CMD bin/bash