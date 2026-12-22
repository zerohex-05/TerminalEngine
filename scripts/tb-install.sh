#!/usr/bin/env bash
set -euo pipefail

APP=com.kristianduske.TrenchBroom
GAMES="$HOME/.var/app/$APP/data/TrenchBroom/games"
SRC="$PWD/trenchbroom"

mkdir -p "$GAMES"

if [[ -L "$GAMES/terminal" ]]; then
  rm "$GAMES/terminal"
elif [[ -e "$GAMES/terminal" ]]; then
  echo "$GAMES/terminal exists and it is not a symlink. Move it" >&2
  exit 1
fi

ln -s "$SRC" "$GAMES/terminal"
flatpak override --user --filesystem="$PWD/data:ro" com.kristianduske.TrenchBroom
flatpak run --command=ls "$APP" -l "$GAMES/terminal/"
