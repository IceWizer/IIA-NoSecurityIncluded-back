#!/bin/sh

# Check library
ls -l /usr/lib/libargon2*

# Check headers
ls -l /usr/include/argon2.h

set -e  # Exit immediately if any command fails

BUILD_TYPE=${1:-Debug}  # Default to "Debug" if no argument
NPROC=$(nproc 2>/dev/null || echo 1)  # Fallback to 1 if `nproc` fails (Alpine)

# Clean up previous builds
rm -rf tmp && mkdir -p tmp && cd tmp

# Function to install a module
install_module() {
    local BUILD_TYPE=$1
    local MODULE_NAME=$2
    local BASE_URL=$3

    echo "\n\n=== INSTALLING MODULE '$MODULE_NAME' ($BUILD_TYPE) using $NPROC threads ===\n"

    git clone --depth=1 "$BASE_URL$MODULE_NAME.git"  # Added .git suffix for clarity
    cd "$MODULE_NAME"
    mkdir -p build && cd build

    # Common CMake flags for oatpp
    cmake \
        -DCMAKE_BUILD_TYPE="$BUILD_TYPE" \
        -DOATPP_BUILD_TESTS=OFF \
        -DCMAKE_INSTALL_PREFIX=/usr/local \
        ..
    make install -j "$NPROC"

    cd ../..  # Return to tmp/
}

# Install modules
install_module "$BUILD_TYPE" oatpp https://github.com/oatpp/
install_module "$BUILD_TYPE" oatpp-swagger https://github.com/oatpp/
install_module "$BUILD_TYPE" oatpp-postgresql https://github.com/oatpp/

# Cleanup
cd .. && rm -rf tmp
