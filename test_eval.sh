#!/bin/bash
# push_swap: tests from the evaluation scale. Run from the project root: bash test_eval.sh

CK=./checker_linux
PASS=0
FAIL=0

title() { printf '\n=== %s ===\n' "$1"; }
ok()    { PASS=$((PASS + 1)); echo "  [OK] $1"; }
ko()    { FAIL=$((FAIL + 1)); echo "  [KO] $1"; }
check() { local name=$1; shift; if "$@"; then ok "$name"; else ko "$name"; fi; }
rand()  { shuf -i 1-"$2" -n "$1" | tr '\n' ' '; }
count() { ./push_swap "$@" 2>/dev/null | wc -l; }
sorts() { # flag_or_empty "numbers"
	[ "$(./push_swap $1 $2 2>/dev/null | $CK $2 2>&1)" = "OK" ]
}
is_error() { # command args...
	local err out rc
	out=$("$@" </dev/null 2>/dev/null)
	rc=$?
	err=$("$@" </dev/null 2>&1 >/dev/null)
	[ -z "$out" ] && [ "$err" = "Error" ] && [ $rc -lt 128 ]
}
silent() { # command args...
	local out rc
	out=$("$@" </dev/null 2>&1)
	rc=$?
	[ -z "$out" ] && [ $rc -lt 128 ]
}
ck_says() { # expected instructions numbers
	[ "$(printf "$2" | ./checker $3 2>&1)" = "$1" ]
}

title "README"
if [ -f README.md ]; then
	check "first line (italic, 2 logins)" grep -qE '^[*_]This activity has been created as part of the 42 curriculum by [^,]+, [^,]+[*_]\.?[[:space:]]*$' <(head -n 1 README.md)
	for s in Description Instructions Resources Algorithm Contribution; do
		check "section: $s" grep -qiE "^#+.*$s" README.md
	done
else
	ko "README.md missing"
fi

title "Git"
if git rev-parse --git-dir >/dev/null 2>&1; then
	if git ls-files | grep -qE '\.o$|^push_swap$|^checker$|_checker$|checker_(linux|Mac)$'; then
		ko "objects or binaries are committed"
	else
		ok "no objects or binaries committed"
	fi
	echo "  Contributors (must be 2 learners):"
	git shortlog -sne HEAD | sed 's/^/    /'
else
	ko "not a git repository"
fi

title "Norminette"
if norminette main.c push_swap.h bench flags operations parsing utils bonus >/dev/null 2>&1; then
	ok "norminette"
else
	ko "norminette (run it to see the errors)"
fi

title "Makefile"
for r in all clean fclean re; do
	check "rule: $r" grep -qE "^$r[[:space:]]*:" Makefile
done
check "NAME variable" grep -qE '^NAME[[:space:]]*=' Makefile
check "flags -Wall -Wextra -Werror" grep -qE -- '-Wall -Wextra -Werror' Makefile
make fclean >/dev/null 2>&1
check "make" make -s
check "no relink (make)" test -z "$(make 2>&1 | grep -E '^cc ')"
make clean >/dev/null 2>&1
check "clean removes .o" test -z "$(find . -name '*.o')"
make fclean >/dev/null 2>&1
check "fclean removes push_swap" test ! -e push_swap
check "make re" make -s re
check "make bonus" make -s bonus
check "no relink (bonus)" test -z "$(make bonus 2>&1 | grep -E '^cc ')"

if [ ! -x push_swap ] || [ ! -x "$CK" ]; then
	echo "push_swap or $CK is missing or not executable. Stopping."
	exit 1
fi

title "Error management"
check "non numeric" is_error ./push_swap 1 abc 3
check "duplicate" is_error ./push_swap 1 2 1
check "bigger than INT_MAX" is_error ./push_swap 1 2147483648
check "no parameters: silent" silent ./push_swap

title "Strategy flags: 5 4 3 2 1"
for f in --simple --medium --complex --adaptive ""; do
	check "${f:-no flag}" sorts "$f" "5 4 3 2 1"
done
check "no flag = --adaptive" test "$(./push_swap 5 4 3 2 1)" = "$(./push_swap --adaptive 5 4 3 2 1)"

title "Already sorted: no output"
for a in "42" "2 3" "0 1 2 3" "0 1 2 3 4 5 6 7 8 9"; do
	check "$a" silent ./push_swap $a
done

title "3 numbers (all 6 orders, max 5 ops, good 3)"
worst=0
bad=0
for a in "0 1 2" "0 2 1" "1 0 2" "1 2 0" "2 0 1" "2 1 0"; do
	sorts "" "$a" || bad=1
	n=$(count $a)
	[ $n -gt $worst ] && worst=$n
done
check "all sorted, worst = $worst ops" test $bad -eq 0 -a $worst -le 5

title "5 numbers (all 120 orders, max 15 ops, good 12)"
worst=0
bad=0
for a in 1 2 3 4 5; do for b in 1 2 3 4 5; do for c in 1 2 3 4 5; do
for d in 1 2 3 4 5; do for e in 1 2 3 4 5; do
	p="$a $b $c $d $e"
	[ $(echo "$p" | tr ' ' '\n' | sort -u | wc -l) -eq 5 ] || continue
	sorts "" "$p" || bad=1
	n=$(count $p)
	[ $n -gt $worst ] && worst=$n
done; done; done; done; done
check "all sorted, worst = $worst ops" test $bad -eq 0 -a $worst -le 15

title "Bench and disorder"
out=$(./push_swap --bench --simple 5 4 3 2 1 2>/dev/null)
check "stdout has only instructions" test -z "$(echo "$out" | grep -vE '^(sa|sb|ss|pa|pb|ra|rb|rr|rra|rrb|rrr)$')"
err=$(./push_swap --bench --simple 5 4 3 2 1 2>&1 >/dev/null)
for w in disorder strategy total_ops sa: pb: rrr:; do
	check "bench shows $w" grep -q "$w" <<<"$err"
done
check "sorted input: 0.00%" grep -q ' 0\.00%' <<<"$(./push_swap --bench 1 2 3 4 5 2>&1)"
check "reversed input: 100.00%" grep -q '100\.00%' <<<"$(./push_swap --bench 5 4 3 2 1 2>&1)"

title "100 numbers (pass < 2000, good < 1500, excellent < 700)"
for i in 1 2 3; do
	ARG=$(rand 100 500)
	n=$(count $ARG)
	if sorts "" "$ARG" && [ $n -lt 2000 ]; then ok "run $i: $n ops"; else ko "run $i: $n ops"; fi
done

title "500 numbers (pass < 12000, good < 8000, excellent < 5500)"
for i in 1 2; do
	ARG=$(rand 500 1000)
	n=$(count $ARG)
	if sorts "" "$ARG" && [ $n -lt 12000 ]; then ok "run $i: $n ops"; else ko "run $i: $n ops"; fi
done

title "50 numbers, same input for every strategy"
ARG=$(rand 50 200)
for f in --simple --medium --complex --adaptive ""; do
	check "${f:-no flag}: $(count $f $ARG) ops" sorts "$f" "$ARG"
done
wins=0
for i in $(seq 20); do
	ARG=$(rand 50 200)
	[ $(count --complex $ARG) -lt $(count --simple $ARG) ] && wins=$((wins + 1))
done
check "--complex beats --simple in $wins/20 runs" test $wins -gt 10

title "Bonus: checker errors"
check "non numeric" is_error ./checker 1 abc
check "duplicate" is_error ./checker 1 1
check "bigger than INT_MAX" is_error ./checker 2147483648
check "no parameters: silent" silent ./checker
check "unknown action" ck_says Error 'xx\n' "2 1 0"
check "space before action" ck_says Error ' sa\n' "2 1 0"
check "space after action" ck_says Error 'sa \n' "2 1 0"

title "Bonus: checker KO / OK"
check "KO: sa pb rrr" ck_says KO 'sa\npb\nrrr\n' "0 9 1 8 2 7 3 6 4 5"
check "OK: empty on 0 1 2" ck_says OK '' "0 1 2"
check "OK: list from the scale" ck_says OK 'pb\nra\npb\nra\nsa\nra\npa\npa\n' "0 9 1 8 2"
for i in 1 2 3; do
	ARG=$(rand 20 100)
	check "random OK $i" test "$(./push_swap $ARG | ./checker $ARG)" = "OK"
	check "random KO $i" ck_says KO 'sa\nsa\n' "3 1 2 $((i + 10))"
done

title "Leaks (valgrind)"
if command -v valgrind >/dev/null; then
	VG="valgrind -q --leak-check=full --show-leak-kinds=all --errors-for-leak-kinds=all --error-exitcode=99"
	leak() { # name instructions program args...
		local name=$1 input=$2
		shift 2
		printf "$input" | $VG "$@" >/dev/null 2>&1
		local rc=$?
		if [ $rc -ne 99 ] && [ $rc -lt 128 ]; then ok "$name"; else ko "$name"; fi
	}
	leak "push_swap sort" '' ./push_swap $(rand 100 500)
	leak "push_swap duplicate" '' ./push_swap 1 2 2
	leak "push_swap bad value" '' ./push_swap 1 2 abc
	leak "push_swap empty string" '' ./push_swap ""
	leak "checker valid" 'sa\n' ./checker 2 1 3
	leak "checker bad action, more lines" 'xx\nsa\nsa\n' ./checker 2 1 0
	leak "checker duplicate" '' ./checker 1 1
else
	ko "valgrind not installed"
fi

printf '\n=== RESULT: %d OK, %d KO ===\n' $PASS $FAIL
echo "By hand: explain the 4 algorithms, both know all the code, add --count-only in 10 minutes."
