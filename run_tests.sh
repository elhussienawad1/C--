#!/usr/bin/env bash
# Runs every test program.
#   tests/valid/*.cmm     must compile with no errors (warnings are allowed)
#   tests/invalid/*.cmm   must fail with a lexical/syntax error
#   tests/semantic/*.cmm  must fail with a semantic error
#   tests/warnings/*.cmm  must compile (no errors) and print the EXPECTed warnings
# A failing test may contain lines
#   // EXPECT-LINE: N      some error message must mention "line N"
#   // EXPECT: text        some message must contain this text
cd "$(dirname "$0")"
pass=0; fail=0

for f in tests/valid/*.cmm; do
    if out=$(./compiler "$f" 2>&1); then
        pass=$((pass + 1)); echo "PASS  $f"
    else
        fail=$((fail + 1)); echo "FAIL  $f (expected success)"
        grep -E '(error|warning) at line' <<< "$out" | sed 's/^/      /'
    fi
done

check_failing() {   # $1 = file, $2 = pattern that identifies the error kind
    local f=$1 kind=$2 out code ok=1
    out=$(./compiler "$f" 2>&1); code=$?
    local errs
    errs=$(grep -E "$kind" <<< "$out")
    if [ $code -eq 0 ] || [ -z "$errs" ]; then
        fail=$((fail + 1)); echo "FAIL  $f (expected a ${kind%% *} error)"; return
    fi
    for n in $(sed -nE 's#.*//[[:space:]]*EXPECT-LINE:[[:space:]]*([0-9]+).*#\1#p' "$f"); do
        grep -qE "line $n([^0-9]|$)" <<< "$errs" || { ok=0; echo "FAIL  $f (no error on line $n)"; }
    done
    while IFS= read -r msg; do
        [ -z "$msg" ] && continue
        grep -qF -- "$msg" <<< "$out" || { ok=0; echo "FAIL  $f (no message containing \"$msg\")"; }
    done < <(sed -nE 's#.*//[[:space:]]*EXPECT:[[:space:]]*(.*[^[:space:]])[[:space:]]*$#\1#p' "$f")
    if [ $ok -eq 1 ]; then
        pass=$((pass + 1)); echo "PASS  $f -> $(head -1 <<< "$errs")"
    else
        fail=$((fail + 1)); sed 's/^/      /' <<< "$errs"
    fi
}

for f in tests/invalid/*.cmm;  do check_failing "$f" "(Lexical|Syntax) error"; done
for f in tests/semantic/*.cmm; do check_failing "$f" "Semantic error"; done

for f in tests/warnings/*.cmm; do
    out=$(./compiler "$f" 2>&1); code=$?; ok=1
    [ $code -ne 0 ] && { ok=0; echo "FAIL  $f (expected success)"; }
    while IFS= read -r msg; do
        [ -z "$msg" ] && continue
        grep -qF -- "$msg" <<< "$out" || { ok=0; echo "FAIL  $f (no message containing \"$msg\")"; }
    done < <(sed -nE 's#.*//[[:space:]]*EXPECT:[[:space:]]*(.*[^[:space:]])[[:space:]]*$#\1#p' "$f")
    if [ $ok -eq 1 ]; then pass=$((pass + 1)); echo "PASS  $f"
    else fail=$((fail + 1)); grep -E '(error|warning) at line' <<< "$out" | sed 's/^/      /'; fi
done

echo
echo "$pass passed, $fail failed"
[ $fail -eq 0 ]
