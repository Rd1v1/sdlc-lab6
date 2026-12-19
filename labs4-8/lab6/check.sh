#!/bin/sh
set -eu

export LC_ALL=C
export ASAN_OPTIONS=exitcode=77
export UBSAN_OPTIONS=halt_on_error=1:exitcode=78
umask 077
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
mkdir "$work/catalog"
printf 'data' > "$work/catalog/test file"
ln -s 'test file' "$work/catalog/link"

gcc --version | head -n 1
gdb --version | head -n 1
printf 'UID=%s\n' "$(id -u)"
printf 'ASan + UBSan: testing fixed.c\n'

check_success() {
    ./checked < "$work/input" > "$work/out" 2> "$work/err" || {
        cat "$work/err" >&2
        exit 1
    }
    test ! -s "$work/err"
}

check_rejection() {
    status=0
    ./checked < "$work/input" > "$work/out" 2> "$work/err" || status=$?
    test "$status" -eq 1
    test ! -s "$work/out"
    test "$(cat "$work/err")" = "$2"
    printf 'PASS %s (exit 1)\n' "$1"
}

printf '%s\r\n' "$work/catalog" > "$work/input"
check_success
grep -Eq '^- 0600 1 10001 10001 4 [^ ]+ test file$' "$work/out"
grep -Eq '^l [0-7]{4} 1 10001 10001 9 [^ ]+ link$' "$work/out"
printf 'PASS directory metadata and symlink, CRLF input\n'

printf '%s' "$work/catalog/test file" > "$work/input"
check_success
grep -Eq '^- 0600 1 10001 10001 4 [^ ]+ .*/test file$' "$work/out"
printf 'PASS file path with spaces, EOF without newline\n'

printf 'literal' > "$work/catalog/name;touch marker"
printf '%s\n' "$work/catalog/name;touch marker" > "$work/input"
check_success
grep -Fq "$work/catalog/name;touch marker" "$work/out"
test ! -e marker
printf 'PASS shell metacharacters in file name are treated as path data\n'

printf '%4095s\n' . | tr ' ' / > "$work/input"
check_success
printf 'PASS 4095-byte path\n'

printf '\n' > "$work/input"
check_rejection empty 'Expected a path.'
printf '%s\n' "$work/missing" > "$work/input"
check_rejection missing 'opendir: No such file or directory'
printf '%4096d\n' 0 > "$work/input"
check_rejection oversized 'Invalid or oversized path.'
printf '.\000ignored\n' > "$work/input"
check_rejection NUL 'Invalid or oversized path.'

printf '.\n' > "$work/input"

gdb -nx --batch --return-child-result \
    -ex 'set disable-randomization off' \
    -ex 'break read_path' -ex "run < $work/input" \
    -ex 'printf "read_path capacity = %zu\n", size' \
    -ex continue --args ./fixed > "$work/gdb" 2>&1 || {
        cat "$work/gdb" >&2
        exit 1
    }
grep -Fx 'read_path capacity = 4096' "$work/gdb"
grep -Fq 'exited normally' "$work/gdb"
printf 'PASS GDB breakpoint and normal exit\n'
