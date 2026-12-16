#!/usr/bin/env bash
# Runs every test program.
#   tests/valid/*.cmm   must parse successfully (exit code 0)
#   tests/invalid/*.cmm must fail; if the file has a line "// EXPECT-LINE: N",
#                       the error message must mention "line N"
cd "$(dirname "$0")"
pass=0; fail=0

for f in tests/valid/*.cmm; do
    if out=$(./compiler "$f" 2>&1); then
        pass=$((pass + 1)); echo "PASS  $f"
    else
        fail=$((fail + 1)); echo "FAIL  $f (expected success)"; echo "$out" | sed 's/^/      /'
    fi
done

for f in tests/invalid/*.cmm; do
    out=$(./compiler "$f" 2>&1)
    code=$?
    expect=$(grep -oP '//\s*EXPECT-LINE:\s*\K[0-9]+' "$f" | head -1)
    if [ $code -eq 0 ]; then
        fail=$((fail + 1)); echo "FAIL  $f (expected an error)"
    elif [ -n "$expect" ] && ! grep -q "line $expect\b" <<< "$out"; then
        fail=$((fail + 1)); echo "FAIL  $f (expected error on line $expect)"; echo "$out" | sed 's/^/      /'
    else
        pass=$((pass + 1)); echo "PASS  $f -> $(head -1 <<< "$out")"
    fi
done

echo
echo "$pass passed, $fail failed"
[ $fail -eq 0 ]
