#!/bin/sh
# Map validation tests. Nothing here ever opens a game window.
#
#   make test            run everything
#   LEAKS=1 make test    also run every map through `leaks` (macOS only)

cd "$(dirname "$0")/.." || exit 1

CHECK=${CHECK:-./tests/check_map}
GAME=${GAME:-./so_long}
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT

total=0
failed=0

pass() {
	total=$((total + 1))
	printf '  ok    %s\n' "$1"
}

fail() {
	total=$((total + 1))
	failed=$((failed + 1))
	printf '  FAIL  %s\n' "$1"
}

# expect_valid <map>: the checker must accept the map silently
expect_valid() {
	out=$($CHECK "$1" 2>&1)
	if [ $? -eq 0 ] && [ -z "$out" ]; then
		pass "$1"
	else
		fail "$1 (expected it to be valid)"
	fi
}

# expect_error <label> <command...>: exit status != 0 and stderr starts
# with "Error" followed by a message
expect_error() {
	label=$1
	shift
	out=$("$@" 2>&1 >/dev/null)
	status=$?
	first=$(printf '%s\n' "$out" | sed -n 1p)
	msg=$(printf '%s\n' "$out" | sed -n 2p)
	if [ $status -ne 0 ] && [ "$first" = "Error" ] && [ -n "$msg" ]; then
		pass "$label"
	else
		fail "$label (status=$status, stderr='$out')"
	fi
}

# expect_no_leaks <map>: only with LEAKS=1
expect_no_leaks() {
	if leaks --atExit -- $CHECK "$1" 2>&1 | grep -q ' 0 leaks for 0 total'; then
		pass "no leaks: $1"
	else
		fail "leaks found: $1"
	fi
}

# make_map <file> <height>: valid map, 5 tiles wide, <height> tiles tall
make_map() {
	awk -v h="$2" 'BEGIN {
		print "11111"
		for (i = 1; i <= h - 2; i++)
			print (i == 1 ? "1PCE1" : "10001")
		print "11111"
	}' > "$1"
}

echo "valid maps"
for f in maps/valid/*.ber; do
	expect_valid "$f"
done

echo "invalid maps"
for f in maps/invalid/*.ber; do
	expect_error "$f" $CHECK "$f"
done

echo "command line"
expect_error "no arguments" $GAME
expect_error "two arguments" $GAME maps/valid/minimal.ber maps/valid/map.ber
expect_error "wrong extension (.be)" $GAME maps/invalid/wrong_extension.be
cp maps/valid/minimal.ber "$TMP/minimal.bermuda"
expect_error "wrong extension (.bermuda)" $GAME "$TMP/minimal.bermuda"
cp maps/valid/minimal.ber "$TMP/ber"
expect_error "no extension" $GAME "$TMP/ber"
expect_error "missing file" $GAME "$TMP/nope.ber"
mkdir "$TMP/dir.ber"
expect_error "directory instead of a file" $GAME "$TMP/dir.ber"

echo "size limits (tile size must stay >= 8px)"
make_map "$TMP/tall_ok.ber" 125
expect_valid "$TMP/tall_ok.ber"
make_map "$TMP/tall_ko.ber" 126
expect_error "map 126 tiles tall is rejected" $CHECK "$TMP/tall_ko.ber"

if [ -n "$LEAKS" ]; then
	echo "memory leaks (error paths and valid maps)"
	for f in maps/invalid/*.ber maps/valid/*.ber; do
		expect_no_leaks "$f"
	done
fi

echo
echo "$((total - failed))/$total tests passed"
[ $failed -eq 0 ]
