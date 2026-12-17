#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD="$ROOT/build"

CXX="${CXX:-g++}"
CXXFLAGS=(
    -std=c++17
    -Wall
    -Wextra
    -Wpedantic
    -Wconversion
    -Wsign-conversion
    -Wshadow
    -g
    -O0
)

OSG_PKG="${OSG_PKG:-openscenegraph}"

# Everything outside platform/osg and main.cpp. Must build without OSG.
CORE_DIRS=(math core input physics snapshot simulation)
CORE_LIB="$BUILD/libgame-core.a"

mkdir -p "$BUILD"

find_sources() {
    find "$@" -type f -name '*.cpp' -print0 | sort -z
}

load_osg_flags() {
    if ! pkg-config --exists "$OSG_PKG"; then
        echo "ERROR: pkg-config module '$OSG_PKG' not found."
        exit 1
    fi

    OSG_CFLAGS=($(pkg-config --cflags "$OSG_PKG"))
    OSG_LIBS=($(pkg-config --libs "$OSG_PKG"))
}

# The compiler alone would not catch this when OSG is in /usr/include.
check_separation() {
    if grep -rnE '#include [<"](osg|platform/)' \
        "$ROOT/include" "$ROOT/src" \
        --exclude=main.cpp --exclude-dir=platform; then
        echo "ERROR: core code must not include OSG or platform headers."
        exit 1
    fi
}

build_core() {
    echo "==> Building core library"
    check_separation

    local objects=()
    local source object
    rm -rf -- "$BUILD/obj"

    for dir in "${CORE_DIRS[@]}"; do
        mkdir -p "$BUILD/obj/$dir"
        while IFS= read -r -d '' source; do
            object="$BUILD/obj/$dir/$(basename "${source%.cpp}").o"
            "$CXX" "${CXXFLAGS[@]}" -I"$ROOT/include" -c "$source" -o "$object"
            objects+=("$object")
        done < <(find_sources "$ROOT/src/$dir")
    done

    rm -f -- "$CORE_LIB"
    ar rcs "$CORE_LIB" "${objects[@]}"
}

build_app() {
    build_core
    load_osg_flags
    echo "==> Building application"

    mapfile -d '' PLATFORM_SOURCES < <(find_sources "$ROOT/src/platform/osg")

    "$CXX" "${CXXFLAGS[@]}" \
        -I"$ROOT/include" \
        "${OSG_CFLAGS[@]}" \
        "$ROOT/src/main.cpp" \
        "${PLATFORM_SOURCES[@]}" \
        "$CORE_LIB" \
        -o "$BUILD/osg-experiment" \
        "${OSG_LIBS[@]}"
}

run_app() {
    echo "==> Running application"
    "$BUILD/osg-experiment"
}

# Core tests need no OSG, which shows that the game can run headless.
build_core_tests() {
    build_core
    echo "==> Building core tests"

    mapfile -d '' TEST_SOURCES < <(
        find "$ROOT/tests" -maxdepth 1 -type f -name '*.cpp' -print0 | sort -z
    )

    "$CXX" "${CXXFLAGS[@]}" \
        -I"$ROOT/include" \
        "${TEST_SOURCES[@]}" \
        "$CORE_LIB" \
        -o "$BUILD/core-tests" \
        -lgtest_main -lgtest -pthread
}

build_osg_tests() {
    build_core
    load_osg_flags
    echo "==> Building OSG tests"

    mapfile -d '' TEST_SOURCES < <(find_sources "$ROOT/tests/platform/osg")
    mapfile -d '' PLATFORM_SOURCES < <(find_sources "$ROOT/src/platform/osg")

    "$CXX" "${CXXFLAGS[@]}" \
        -I"$ROOT/include" \
        "${OSG_CFLAGS[@]}" \
        "${TEST_SOURCES[@]}" \
        "${PLATFORM_SOURCES[@]}" \
        "$CORE_LIB" \
        -o "$BUILD/osg-tests" \
        -lgtest_main -lgtest -pthread \
        "${OSG_LIBS[@]}"
}

build_tests() {
    build_core_tests
    build_osg_tests
}

run_core_tests() {
    echo "==> Running core tests"
    "$BUILD/core-tests"
}

run_tests() {
    run_core_tests
    echo "==> Running OSG tests"
    "$BUILD/osg-tests"
}

format() {
    echo "==> Formatting source files"

    find "$ROOT/src" "$ROOT/include" "$ROOT/tests" \
        -type f \( -name '*.cpp' -o -name '*.hpp' -o -name '*.h' \) \
        -print0 |
        xargs -0 -r clang-format -i
}

lint() {
    echo "==> Running clang-tidy"
    load_osg_flags

    mapfile -d '' SOURCES < <(
        find_sources "$ROOT/src" "$ROOT/tests"
    )

    clang-tidy "${SOURCES[@]}" \
        -- -std=c++17 \
        -I"$ROOT/include" \
        "${OSG_CFLAGS[@]}"
}

clean() {
    echo "==> Cleaning build directory"
    rm -rf -- "$BUILD"
}

status() {
    echo "==> Checking project status"
    echo

    local missing=0

    # Required development tools
    echo "Development tools:"

    local tools=(
        "$CXX"
        pkg-config
        clang-format
        clang-tidy
        find
    )

    for tool in "${tools[@]}"; do
        if command -v "$tool" >/dev/null 2>&1; then
            printf "  [OK]      %s\n" "$tool"
        else
            printf "  [MISSING] %s\n" "$tool"
            missing=1
        fi
    done

    echo
    echo "Required libraries:"

    # OpenSceneGraph
    if pkg-config --exists "$OSG_PKG"; then
        echo "  [OK]      OpenSceneGraph ($OSG_PKG)"
    else
        echo "  [MISSING] OpenSceneGraph ($OSG_PKG)"
        missing=1
    fi

    # Google Test
    if pkg-config --exists gtest 2>/dev/null; then
        echo "  [OK]      Google Test"
    elif [[ -f /usr/include/gtest/gtest.h ]]; then
        echo "  [OK]      Google Test (header found)"
    else
        echo "  [MISSING] Google Test"
        missing=1
    fi

    echo
    echo "Build artifacts:"

    if [[ -x "$BUILD/osg-experiment" ]]; then
        echo "  [OK]      Application built"
    else
        echo "  [MISSING] Application not built"
    fi

    if [[ -x "$BUILD/core-tests" && -x "$BUILD/osg-tests" ]]; then
        echo "  [OK]      Tests built"
    else
        echo "  [MISSING] Tests not built"
    fi

    echo

    if (( missing == 0 )); then
        echo "Dependency status: OK"
    else
        echo "Dependency status: MISSING REQUIREMENTS"
    fi
}

install() {
    sudo dnf install \
        gcc-c++ \
        pkgconf-pkg-config \
        OpenSceneGraph-devel \
        gtest-devel \
        clang-tools-extra \
        clang-format \
        findutils
}

case "${1:-all}" in # All is default
    build-all)
        build_app
        build_tests
        ;;
    build-app)
        build_app
        ;;
    run-app)
        build_app
        run_app
        ;;
    run-tests)
        build_tests
        run_tests
        ;;
    run-core-tests)
        build_core_tests
        run_core_tests
        ;;
    format)
        format
        ;;
    lint)
        lint
        ;;
    clean)
        clean
        ;;
    status)
        status
        ;;
    install)
        install
        ;;
    *)
        echo "Usage: $0 {build-all|build-app|run-app|run-tests|run-core-tests|format|lint|clean|status|install}"
        exit 1
        ;;
esac
