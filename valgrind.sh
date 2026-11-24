#!/bin/bash

PROJECT_DIR="$(cd "$(dirname "$0")" && pwd)"

file=$(cd "$PROJECT_DIR" && find scenes -type f -name "*.rt" | zenity \
  --list \
  --title="Pick a scene .rt" \
  --column="File .rt" \
  --width=700 \
  --height=500 \
  2>/dev/null
)

if [ -z "$file" ]; then
    echo "No file selected."
    exit 1
fi

cd "$PROJECT_DIR" || exit 1
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./miniRT "$file"