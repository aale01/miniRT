#!/bin/bash

PROJECT_DIR="$(cd "$(dirname "$0")" && pwd)"

dir=$(cd "$PROJECT_DIR" && find scenes -mindepth 1 -type d | sort -fV | fzf \
    --header="scenes/" \
    --prompt="Select directory > " \
    --height=80% \
    --layout=reverse \
    --border \
    --no-multi \
    --no-sort
)

if [ -z "$dir" ]; then
    echo "No file selected."
    exit 1
fi

file=$(cd "$PROJECT_DIR" && find "$dir" -maxdepth 1 -type f -name "*.rt" -printf '%f\n' | sort -fV | fzf \
    --header="$dir/" \
    --prompt="Select scene .rt > " \
    --height=80% \
    --layout=reverse \
    --border \
    --no-multi \
    --no-sort
)

if [ -z "$file" ]; then
    echo "No file selected."
    exit 1
fi

file="$dir/$file"

cd "$PROJECT_DIR" || exit 1
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./miniRT "$file"