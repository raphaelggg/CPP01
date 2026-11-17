#!/bin/bash
# Tests de l'ex04 : lancer depuis le dossier ex04, apres `make`
#   ./tests/test.sh

TESTS_DIR="$(cd "$(dirname "$0")" && pwd)"
BIN="$TESTS_DIR/../sed"

if [ ! -x "$BIN" ]; then
	echo "Binaire introuvable : $BIN (as-tu fait make ?)"
	exit 1
fi

# On travaille sur une copie pour ne pas laisser de .replace dans tests/
WORK="$(mktemp -d)"
trap 'chmod -R u+rw "$WORK" 2>/dev/null; rm -rf "$WORK"' EXIT
cp "$TESTS_DIR"/*.txt "$WORK"

GREEN="\033[32m"; RED="\033[31m"; YELLOW="\033[33m"; RESET="\033[0m"
pass=0; fail=0

ok()   { echo -e "${GREEN}[OK]${RESET} $1"; pass=$((pass + 1)); }
ko()   { echo -e "${RED}[KO]${RESET} $1"; fail=$((fail + 1)); }
skip() { echo -e "${YELLOW}[--]${RESET} $1"; }

# check_replace <nom> <fichier> <s1> <s2> <contenu attendu>
check_replace() {
	local name="$1" file="$WORK/$2" s1="$3" s2="$4" expected="$5"
	rm -f "$file.replace"
	"$BIN" "$file" "$s1" "$s2" > /dev/null 2>&1
	if [ $? -ne 0 ]; then
		ko "$name : le programme a renvoye une erreur"
	elif [ ! -f "$file.replace" ]; then
		ko "$name : $2.replace n'a pas ete cree"
	elif [ "$(cat "$file.replace"; echo x)" != "$(printf "%s" "$expected"; echo x)" ]; then
		ko "$name : contenu different"
		echo "    attendu : $(printf "%q" "$expected")"
		echo "    obtenu  : $(printf "%q" "$(cat "$file.replace")")"
	else
		ok "$name"
	fi
}

# check_error <nom> <arguments...>
check_error() {
	local name="$1"; shift
	"$BIN" "$@" > /dev/null 2>&1
	if [ $? -ne 0 ]; then
		ok "$name"
	else
		ko "$name : le programme aurait du renvoyer une erreur"
	fi
}

echo "=== Remplacements ==="
check_replace "remplacement simple"       basic.txt      "bonjour" "salut" \
	$'salut le monde\nsalut toi\nau revoir\n'
check_replace "aucune occurrence"         basic.txt      "xyz" "abc" \
	$'bonjour le monde\nbonjour toi\nau revoir\n'
check_replace "suppression (s2 vide)"     basic.txt      "bonjour " "" \
	$'le monde\ntoi\nau revoir\n'
check_replace "s2 contient s1 (a -> aa)"  repeat.txt     "a" "aa" \
	$'aaaaaa\nbaab\n'
check_replace "s1 sur plusieurs lignes"   multiline.txt  $'monde\nbonjour' "X" \
	$'fin du X la suite\n'
check_replace "fichier vide"              empty.txt      "a" "b" \
	""
check_replace "pas de retour final"       no_newline.txt "la" "LA" \
	"pas de retour a LA ligne a LA fin"

echo "=== Erreurs ==="
check_error "aucun argument"
check_error "trop peu d'arguments"   "$WORK/basic.txt" "a"
check_error "trop d'arguments"       "$WORK/basic.txt" "a" "b" "c"
check_error "s1 vide"                "$WORK/basic.txt" "" "b"
check_error "fichier inexistant"     "$WORK/inexistant.txt" "a" "b"

if [ "$(id -u)" -eq 0 ]; then
	skip "fichier illisible (ignore : lance en root, chmod n'a pas d'effet)"
else
	chmod 000 "$WORK/basic.txt"
	check_error "fichier illisible"  "$WORK/basic.txt" "a" "b"
	chmod 644 "$WORK/basic.txt"
fi

echo "=== Resultat : $pass OK, $fail KO ==="
[ "$fail" -eq 0 ]
