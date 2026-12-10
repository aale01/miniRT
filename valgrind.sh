#!/bin/bash

PROJECT_DIR="$(cd "$(dirname "$0")" && pwd)"

# Check available selection tool
if command -v fzf >/dev/null 2>&1; then
	SELECTOR="fzf"
elif command -v zenity >/dev/null 2>&1; then
	SELECTOR="zenity"
else
	echo "Error: neither fzf nor zenity is installed."
	exit 1
fi

# Select directory
if [ "$SELECTOR" = "fzf" ]; then
	dir=$(
		cd "$PROJECT_DIR" && find scenes -mindepth 1 -type d | sort -fV | fzf \
			--header="scenes/" \
			--prompt="Select directory > " \
			--height=80% \
			--layout=reverse \
			--border \
			--no-multi \
			--no-sort
	)
else
	dir=$(
		cd "$PROJECT_DIR" && find scenes -mindepth 1 -type d | sort -fV |
			zenity --list \
				--title="Select directory" \
				--text="Select a directory from scenes/" \
				--column="Directory" \
				--height=500 \
				--width=600
	)
fi

if [ -z "$dir" ]; then
	echo "No directory selected."
	exit 1
fi

# Select .rt file
if [ "$SELECTOR" = "fzf" ]; then
	file=$(
		cd "$PROJECT_DIR" && find "$dir" -maxdepth 1 -type f -name "*.rt" -printf '%f\n' | sort -fV | fzf \
			--header="$dir/" \
			--prompt="Select scene .rt > " \
			--height=80% \
			--layout=reverse \
			--border \
			--no-multi \
			--no-sort
	)
else
	file=$(
		cd "$PROJECT_DIR" && find "$dir" -maxdepth 1 -type f -name "*.rt" -printf '%f\n' | sort -fV |
			zenity --list \
				--title="Select scene" \
				--text="Select a .rt scene from $dir" \
				--column="Scene" \
				--height=500 \
				--width=600
	)
fi

if [ -z "$file" ]; then
	echo "No file selected."
	exit 1
fi

file="$dir/$file"

# Run miniRT
cd "$PROJECT_DIR" || exit 1
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./miniRT "$file"

