#!/usr/bin/env bash
# Formats the C and C++ files that differ from HEAD in a checkout, with the clang-format
# version CI checks with (clang_format_version in tools/cloud_setup.sh). wiki_history.sh and
# lab_pointer.sh run it after a relink: a wiki URL in place of a path lengthens a comment,
# and CI's format check would fail on the line it overflows.
#
# Usage: format_changes.sh CHECKOUT
# Installs that clang-format from PyPI into a temporary virtual environment when PATH does
# not find it. Needs bash, git and Python 3 with venv.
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
# Each file finds the .clang-format of its own repository.
(cd "$checkout" && "$formatter" -i -- "${files[@]}")
echo "Formatted ${files[*]} with clang-format $version."
