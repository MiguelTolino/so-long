#!/bin/sh
# Bonus gameplay and parser checks; no graphics context or window is created.
set -eu
cd "$(dirname "$0")/.."
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT
CHECK=./tests/check_bonus
count=0

pass() {
	count=$((count + 1))
	printf '  ok    %s\n' "$1"
}

expect_error() {
	label=$1
	shift
	if "$@" >"$TMP/out" 2>"$TMP/err"; then
		echo "FAIL: $label was accepted" >&2
		exit 1
	fi
	[ "$(sed -n 1p "$TMP/err")" = Error ]
	[ -n "$(sed -n 2p "$TMP/err")" ]
	pass "$label"
}

echo 'bonus maps'
for f in maps/bonus/valid/*.ber; do
	$CHECK "$f"
	pass "$f"
	expect_error "mandatory rejects N: $f" ./tests/check_map "$f"
done
for f in maps/bonus/invalid/*.ber; do
	expect_error "$f" $CHECK "$f"
done

echo 'gameplay'
$CHECK --logic
for mode in player-loss patrol-loss win escape destroy; do
	$CHECK "--$mode" >"$TMP/out" 2>"$TMP/err"
	[ ! -s "$TMP/err" ]
	if [ "$mode" = win ]; then
		grep -q '^You win! Total moves: 2$' "$TMP/out"
	elif [ "$mode" = escape ] || [ "$mode" = destroy ]; then
		[ ! -s "$TMP/out" ]
	else
		grep -q '^Game over! An enemy caught you\.$' "$TMP/out"
	fi
	pass "$mode exits cleanly"
done

if [ -n "${LEAKS:-}" ]; then
	echo 'bonus memory leaks'
	for f in maps/bonus/valid/*.ber maps/bonus/invalid/*.ber \
		--logic --player-loss --patrol-loss --win --escape --destroy; do
		leaks --atExit -- $CHECK "$f" >"$TMP/leaks" 2>&1 || true
		if ! grep -q ' 0 leaks for 0 total' "$TMP/leaks"; then
			cat "$TMP/leaks"
			exit 1
		fi
		pass "no leaks: $f"
	done
fi
printf '\n%s bonus integration checks passed\n' "$count"
