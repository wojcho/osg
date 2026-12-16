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

mkdir -p "$BUILD"

if ! pkg-config --exists "$OSG_PKG"; then
    echo "ERROR: pkg-config module '$OSG_PKG' not found."
    exit 1
fi

OSG_CFLAGS=($(pkg-config --cflags "$OSG_PKG"))
OSG_LIBS=($(pkg-config --libs "$OSG_PKG"))

find_sources() {
    find "$@" -type f -name '*.cpp' -print0 | sort -z
}

build_app() {
    echo "==> Building application"

    mapfile -d '' APP_SOURCES < <(find_sources "$ROOT/src")

    "$CXX" "${CXXFLAGS[@]}" \
        -I"$ROOT/include" \
        "${OSG_CFLAGS[@]}" \
        "${APP_SOURCES[@]}" \
        -o "$BUILD/osg-experiment" \
        "${OSG_LIBS[@]}"
}

run_app() {
    echo "==> Running application"
    "$BUILD/osg-experiment"
}

build_tests() {
    echo "==> Building tests"

    mapfile -d '' TEST_SOURCES < <(find_sources "$ROOT/tests")
    mapfile -d '' APP_SOURCES < <(find_sources \
        "$ROOT/src/math" \
        "$ROOT/src/core" \
        "$ROOT/src/input" \
        "$ROOT/src/snapshot" \
        "$ROOT/src/platform"
    )

    "$CXX" "${CXXFLAGS[@]}" \
        -I"$ROOT/include" \
        "${TEST_SOURCES[@]}" \
        "${APP_SOURCES[@]}" \
        -o "$BUILD/tests" \
        -lgtest_main -lgtest -pthread \
        "${OSG_LIBS[@]}"
}

run_tests() {
    echo "==> Running tests"
    "$BUILD/tests"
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
    rm -f -- "$BUILD/osg-experiment"
    rm -f -- "$BUILD/tests"
    rm -d -- "$BUILD"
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

    if [[ -x "$BUILD/tests" ]]; then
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
        echo "Usage: $0 {build-all|build-app|run-app|run-tests|format|lint|clean|status|install}"
        exit 1
        ;;
esac
