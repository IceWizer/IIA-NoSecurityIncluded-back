FROM alpine:latest

# Install dependencies (including libstdc++ for C++)
RUN apk update && apk upgrade && \
    apk add --no-cache \
    build-base \
    g++ \
    git \
    make \
    cmake \
    argon2-dev \
    argon2-libs \
    argon2 \
    libstdc++ \
    sqlite-dev \
    postgresql-dev

# Copy scripts with executable permissions
COPY --chmod=755 utility/install-oatpp-modules.sh /service/utility/install-oatpp-modules.sh
COPY --chmod=755 utility/entrypoint.sh /service/utility/entrypoint.sh

# Install oatpp modules (pass build type if needed)
RUN mkdir -p /service/build && \
    /service/utility/install-oatpp-modules.sh  # Use "Release" for production

RUN git clone --depth 1 https://github.com/P-H-C/phc-winner-argon2.git && \
    cd phc-winner-argon2 && \
    make && \
    make install


# Copy source and build
COPY . /service
WORKDIR /service/build
RUN cmake  .. && make -j$(nproc)

EXPOSE 8000

USER root

ENTRYPOINT sh -c "cd /service/build && cmake .. && make && ./crud-exe"
