#!/bin/bash
# =============================================================
# Build all C++ learning files
# Usage: bash build_all.sh
# =============================================================

PASS=0
FAIL=0

compile() {
    local file="$1"
    local std="${2:-c++17}"
    local extra="${3:-}"
    local out="${file%.cpp}"

    if g++ -std="$std" -Wall -Wextra $extra "$file" -o "$out" 2>/dev/null; then
        echo "  [OK]   $file"
        PASS=$((PASS+1))
    else
        echo "  [FAIL] $file"
        g++ -std="$std" -Wall "$file" -o "$out" 2>&1 | head -5
        FAIL=$((FAIL+1))
    fi
}

echo "=============================="
echo " Building Level 01 — Basic"
echo "=============================="
cd "$(dirname "$0")/01_basic"
for f in *.cpp; do compile "$f"; done

echo ""
echo "=============================="
echo " Building Level 02 — Intermediate"
echo "=============================="
cd "../02_intermediate"
for f in *.cpp; do compile "$f"; done

echo ""
echo "=============================="
echo " Building Level 03 — Advanced"
echo "=============================="
cd "../03_advanced"
for f in *.cpp; do
    if [[ "$f" == "05_concurrency.cpp" ]]; then
        compile "$f" "c++17" "-pthread"
    elif [[ "$f" == "07_modern_cpp_features.cpp" ]]; then
        compile "$f" "c++20" || compile "$f" "c++17"
    else
        compile "$f"
    fi
done

echo ""
echo "=============================="
echo " Results: $PASS passed, $FAIL failed"
echo "=============================="
