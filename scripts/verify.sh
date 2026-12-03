#!/usr/bin/env bash

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
CXX="${CXX:-c++}"
PYTHON="${PYTHON:-python3}"
TMP_DIR="$(mktemp -d)"
trap 'rm -rf "$TMP_DIR"' EXIT

COMMON_FLAGS=(
  -std=c++20
  -Wall
  -Wextra
  -Wpedantic
  -Werror
  -pthread
)

echo "Checking verified C++ sources"
while IFS= read -r source; do
  [[ -z "$source" || "$source" == \#* ]] && continue
  [[ -f "$ROOT/$source" ]] || {
    echo "Missing verified source: $source" >&2
    exit 1
  }
  "$CXX" "${COMMON_FLAGS[@]}" -fsyntax-only "$ROOT/$source"
done < "$ROOT/scripts/verified-sources.txt"

echo "Checking intentional compile failures"
expect_compile_failure() {
  local macro="$1"
  local diagnostic_pattern="$2"
  local output

  if output="$(
    "$CXX" "${COMMON_FLAGS[@]}" -D"$macro" \
      "$ROOT/concept-demos/concept-demo-cpp-member-func-ptr/src/bad.cpp" \
      -o "$TMP_DIR/should-not-build" 2>&1
  )"; then
    echo "$macro unexpectedly compiled" >&2
    exit 1
  fi

  if ! grep -Eiq "$diagnostic_pattern" <<<"$output"; then
    echo "$macro failed for an unexpected reason:" >&2
    echo "$output" >&2
    exit 1
  fi
}

expect_compile_failure \
  "SHOW_DIRECT_CALL_ERROR" \
  "must use|not a function or function pointer|pointer-to-member"
expect_compile_failure \
  "SHOW_SIGNATURE_ERROR" \
  "std::function|no matching function|cannot convert|conversion"

echo "Running focused examples"
run_example() {
  local source="$1"
  local name="$2"
  "$CXX" "${COMMON_FLAGS[@]}" "$ROOT/$source" -o "$TMP_DIR/$name"
  "$TMP_DIR/$name" >/dev/null
}

run_example \
  "concept-demos/concept-demo-cpp-int-overflow-trap/main.cpp" \
  "integer-overflow"
run_example \
  "concept-demos/concept-demo-cpp-member-func-ptr/src/good.cpp" \
  "member-function"
run_example \
  "concept-demos/concept-demo-ring-buffer/cpp/RingBufferDemo.cpp" \
  "ring-buffer"
run_example \
  "concept-demos/concept-demo-timing-wheel/main.cpp" \
  "timing-wheel"
run_example \
  "interview/shousi/min_missing_non_negative_integer.cc" \
  "missing-integer"

echo "Running algorithm regression tests"
"$CXX" "${COMMON_FLAGS[@]}" \
  "$ROOT/algorithms/leetcode/207.cc" \
  "$ROOT/algorithms/leetcode/207_test.cc" \
  -o "$TMP_DIR/course-schedule"
"$TMP_DIR/course-schedule"

"$CXX" "${COMMON_FLAGS[@]}" \
  "$ROOT/algorithms/leetcode/994.cc" \
  "$ROOT/algorithms/leetcode/994_test.cc" \
  -o "$TMP_DIR/rotting-oranges"
"$TMP_DIR/rotting-oranges"

"$CXX" "${COMMON_FLAGS[@]}" \
  "$ROOT/algorithms/leetcode/37.cc" \
  "$ROOT/algorithms/leetcode/37_test.cc" \
  -o "$TMP_DIR/sudoku-solver"
"$TMP_DIR/sudoku-solver"

# 146-ttl_test.cc 用 #include 引入 146-ttl.cc，只编译测试文件。
"$CXX" "${COMMON_FLAGS[@]}" \
  "$ROOT/algorithms/leetcode/146-ttl_test.cc" \
  -o "$TMP_DIR/lru-ttl"
"$TMP_DIR/lru-ttl"

"$PYTHON" "$ROOT/scripts/check-markdown-links.py" "$ROOT"
echo "Repository verification passed"
