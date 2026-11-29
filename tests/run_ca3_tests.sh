#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "$0")/.." && pwd)"
BUILD_DIR="$ROOT_DIR/build"
UNIT_WORKSPACE="$BUILD_DIR/ca3-unit-workspace"
APP_WORKSPACE="$BUILD_DIR/ca3-app-workspace"

mkdir -p "$BUILD_DIR" "$UNIT_WORKSPACE/data" "$APP_WORKSPACE/data"

echo "[1/3] Building the application..."
g++ -std=c++11 -Wall -Wextra -pedantic \
    "$ROOT_DIR/src/main.cpp" -o "$BUILD_DIR/book_tracker"

echo "[2/3] Building and running operator / persistence tests..."
g++ -std=c++11 -Wall -Wextra -pedantic \
    "$ROOT_DIR/tests/CA3_Operator_Tests.cpp" -o "$BUILD_DIR/ca3_operator_tests"
(
    cd "$UNIT_WORKSPACE"
    "$BUILD_DIR/ca3_operator_tests"
)

echo "[3/3] Running a menu-level add, confirmed update and delete-confirmation test..."
(
    cd "$APP_WORKSPACE"
    "$BUILD_DIR/book_tracker" <<'INPUT' > "$BUILD_DIR/ca3_menu_test_output.txt"
1
1
Shelf A1
CLI-01
Test Reader
The Test Book
Test Author
Test Challenge
20
100
2
3
CLI-01
4
CLI-01
CLI-01
Updated Reader
Updated Book
Test Author
Test Challenge
30
100
Shelf A2
Y
5
CLI-01
N
5
CLI-01
Y
0
INPUT
)

grep -q "Reading record saved successfully." "$BUILD_DIR/ca3_menu_test_output.txt"
grep -q "Entry Type     : Printed Book" "$BUILD_DIR/ca3_menu_test_output.txt"
grep -q "Reading record updated successfully." "$BUILD_DIR/ca3_menu_test_output.txt"
grep -q "Delete cancelled." "$BUILD_DIR/ca3_menu_test_output.txt"
grep -q "Reading record deleted successfully." "$BUILD_DIR/ca3_menu_test_output.txt"

echo "CA3 application build and automated tests passed."
