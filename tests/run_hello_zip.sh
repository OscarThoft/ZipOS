#!/bin/sh
# Checks that `zipos run hello.zip` prints the greeting, passes arguments
# through and returns the program's exit code.
set -u
ZIPOS="$1"
ARCHIVE="$2"
fail() { echo "FAIL: $1"; exit 1; }

out=$("$ZIPOS" run "$ARCHIVE") || fail "zipos run exited with $?"
[ "$out" = "Hello from ZipOS!" ] || fail "unexpected output: $out"

out=$("$ZIPOS" run "$ARCHIVE" one two) || fail "run with args failed"
echo "$out" | grep -qx "arg 2: two" || fail "arguments not passed: $out"

"$ZIPOS" run "$ARCHIVE" exit 7 >/dev/null
code=$?
[ "$code" -eq 7 ] || fail "expected exit code 7, got $code"

echo "PASS"
