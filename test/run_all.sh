#!/bin/bash
# 编译并运行所有测试
set -e

cd "$(dirname "$0")"

TOTAL_PASS=0
TOTAL_FAIL=0
FAILED_TESTS=""

for src in test_*.cpp; do
  name="${src%.cpp}"
  echo ""
  echo "========================================"
  echo "Compiling $name..."
  g++ -std=c++14 -Wall -Wextra -o "$name" "$src" 2>&1
  echo "Running $name..."
  if ./"$name"; then
    echo "$name: OK"
  else
    echo "$name: FAILED"
    FAILED_TESTS="$FAILED_TESTS $name"
  fi
done

echo ""
echo "========================================"
echo "ALL TESTS COMPLETE"
if [ -n "$FAILED_TESTS" ]; then
  echo "FAILED TESTS:$FAILED_TESTS"
  exit 1
else
  echo "ALL PASSED"
  exit 0
fi
