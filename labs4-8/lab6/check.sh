#!/bin/sh
set -eu

export ASAN_OPTIONS=handle_segv=0
listing=$(printf '.\n' | ./checked)
printf '%s\n' "$listing" | grep -Fx fixed.c
for scenario in empty nonexistent oversized; do
    case "$scenario" in
        empty) input='' ;;
        nonexistent) input='directory-that-does-not-exist' ;;
        oversized) input="$(printf '%4096d' 0)" ;;
    esac
    status=0
    printf '%s\n' "$input" | ./checked || status=$?
    test "$status" -eq 1
    printf 'Rejected %s input\n' "$scenario"
done

debug_input=$(mktemp)
trap 'rm -f "$debug_input"' EXIT
printf '.\n' > "$debug_input"

gdb -nx --batch --return-child-result \
    -ex 'set disable-randomization off' \
    -ex 'break read_path' -ex "run < $debug_input" \
    -ex 'print size' -ex continue --args ./fixed
