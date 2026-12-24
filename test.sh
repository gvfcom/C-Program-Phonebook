#!/bin/sh
# Run the program with typed input and check what it prints.
set -eu

fail() { echo "FAILED: $1"; exit 1; }
contact() { printf '1\n%s\n(11) 5555-0100\nteste@example.com\nF\n30\n60.5\n1.65\n' "$1"; }
names() { grep -E '^(Ana|Aline|Zeca|B)$' | tr '\n' ' '; }

output=$( { contact Zeca; contact Ana; contact B; contact Aline; printf '4\n0\n'; } | ./C-Program-Phonebook)
[ "$(echo "$output" | names)" = 'Aline Ana B Zeca ' ] || fail 'contacts are in alphabetical order'
echo "$output" | grep -q '1.65 m' || fail 'details are shown'

output=$( { contact Zeca; contact Ana; printf '2\nAna\n4\n0\n'; } | ./C-Program-Phonebook)
[ "$(echo "$output" | names)" = 'Zeca ' ] || fail 'a deleted contact is gone'

output=$(printf '3\nNinguem\n2\nNinguem\n4\n9\nabc\n0\n' | ./C-Program-Phonebook)
[ "$(echo "$output" | grep -c 'Nome nao encontrado')" = 2 ] || fail 'unknown names are reported'
echo "$output" | grep -q 'A agenda esta vazia' || fail 'an empty phonebook is reported'
[ "$(echo "$output" | grep -c 'Digite um numero de 0 a 4')" = 2 ] || fail 'invalid options are refused'

long=$(printf '%0500d' 0)
output=$( { contact "$long"; printf '4\n0\n'; } | ./C-Program-Phonebook)
echo "$output" | grep -Eq '^0{100}$' || fail 'a long name is cut to fit'

printf '4\n' | timeout 5 ./C-Program-Phonebook > /dev/null || fail 'the program ends when the input ends'

echo 'All tests passed'
