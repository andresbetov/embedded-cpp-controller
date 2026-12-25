#!/bin/sh
set -eu

root=$(CDPATH= cd -- "$(dirname "$0")/.." && pwd)
tmp=$(mktemp)
trap 'rm -f "$tmp"' EXIT

find "$root/include" "$root/src" "$root/stages" "$root/tests" -type f \
  ! -name '*.md' ! -name 'trap_new.cpp' >"$tmp"

status=0
while IFS= read -r file; do
  if grep -n -E 'std::vector|std::function|std::unique_ptr|std::shared_ptr|make_unique|make_shared|malloc\(|calloc\(|realloc\(' "$file"; then
    status=1
  fi
  if grep -n -E 'std::string([^_A-Za-z0-9]|$)' "$file"; then
    status=1
  fi
  if grep -n -E '#include[[:space:]]*<(vector|memory|functional)>' "$file"; then
    status=1
  fi
  if grep -n -E '#include[[:space:]]*<string>' "$file"; then
    status=1
  fi
  hits=$(grep -n -E '(^|[^A-Za-z0-9_])(new|delete)([^A-Za-z0-9_]|$)' "$file" | grep -v -F '= delete' || true)
  if [ -n "$hits" ]; then
    printf '%s\n' "$hits"
    status=1
  fi
done <"$tmp"

exit "$status"
