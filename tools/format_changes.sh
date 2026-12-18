#!/usr/bin/env bash
set -euo pipefail

checkout=${1:?usage: $0 CHECKOUT}
here=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
version=$(sed -n 's/^clang_format_version=//p' "$here/cloud_setup.sh")

mapfile -t files < <(git -C "$checkout" diff --name-only -- '*.h' '*.hpp' '*.c' '*.cpp')
[[ ${#files[@]} -gt 0 ]] || exit 0

formatter=clang-format
if ! clang-format --version 2> /dev/null | grep -q "version $version"; then
    venv=$(mktemp -d)
    trap 'rm -rf -- "$venv"' EXIT
    python3 -m venv "$venv"
    "$venv/bin/python" -m pip install -q --disable-pip-version-check --only-binary=:all: "clang-format==$version"
    formatter=$venv/bin/clang-format
fi
(cd "$checkout" && "$formatter" -i -- "${files[@]}")
echo "Formatted ${files[*]} with clang-format $version."
