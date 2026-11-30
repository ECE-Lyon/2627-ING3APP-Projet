#!/usr/bin/env bash
# Vérification du projet, utilisée par GitHub Actions à chaque push.
#   1. Compile chaque fichier tests/test_*.c avec tout le code de src/ (sans main.c),
#      puis lance le programme de test obtenu.
#   2. Vérifie que le jeu complet (main.c + src/) compile.
# Code de retour : 0 si tout est bon, 1 sinon.
# Vous pouvez aussi le lancer chez vous (Git Bash, macOS, Linux) : bash .github/scripts/verifier.sh

set -u
shopt -s nullglob

OPTIONS="-std=c99 -Wall -Wextra -g"
SORTIE="build_ci"
mkdir -p "$SORTIE"

sources=(src/*.c)
tests=(tests/test_*.c)
echec=0
bilan=""

# ---------- 1. Les tests ----------
for fichier in "${tests[@]}"; do
  nom=$(basename "$fichier" .c)
  echo ""
  echo "=== $nom ==="
  if ! gcc $OPTIONS -I src -I tests "${sources[@]}" "$fichier" -o "$SORTIE/$nom"; then
    echo "❌ $nom : ERREUR DE COMPILATION (lisez les messages de gcc ci-dessus)"
    bilan="$bilan\n❌ $nom (ne compile pas)"
    echec=1
    continue
  fi
  if timeout 60 "./$SORTIE/$nom"; then
    bilan="$bilan\n✅ $nom"
  else
    bilan="$bilan\n❌ $nom"
    echec=1
  fi
done

# ---------- 2. Le jeu complet ----------
echo ""
echo "=== Compilation du jeu ==="
if gcc $OPTIONS -I src main.c "${sources[@]}" -o "$SORTIE/Arene"; then
  bilan="$bilan\n✅ le jeu compile"
else
  bilan="$bilan\n❌ le jeu ne compile pas"
  echec=1
fi

echo ""
echo "========== BILAN =========="
echo -e "$bilan"
echo ""
if [ $echec -eq 0 ]; then
  echo "🎉 Tout est vert : bravo !"
else
  echo "⛔ Encore du rouge : c'est normal tant que les 5 jours ne sont pas terminés."
fi
exit $echec
