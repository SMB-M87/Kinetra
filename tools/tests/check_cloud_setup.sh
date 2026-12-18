#!/usr/bin/env bash
set -euo pipefail

setup="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)/cloud_setup.sh"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT

export PATH="$scratch:$PATH" TMPDIR="$scratch"
export PACKAGE_LOG="$scratch/packages" PACKAGE_STATUS='install ok installed'
export CLANG_FORMAT_VERSION="$(sed -n 's/^clang_format_version=//p' "$setup")"
cat > "$scratch/dpkg-query" <<'EOF'
#!/usr/bin/env bash
printf '%s\n' "${@: -1}" >> "$PACKAGE_LOG"
# MISSING_PACKAGE, when set, is the one package reported as not installed.
if [[ -n "${MISSING_PACKAGE:-}" && "${@: -1}" == "$MISSING_PACKAGE" ]]; then
    exit 1
fi
printf '%s\n' "$PACKAGE_STATUS"
EOF
cat > "$scratch/clang-format" <<'EOF'
#!/usr/bin/env bash
printf 'clang-format version %s\n' "$CLANG_FORMAT_VERSION"
EOF
export APT_LOG="$scratch/apt" APT_UPDATE_STATUS=1 APT_UPDATE_OUTPUT='' APT_INSTALL_STATUS=1
cat > "$scratch/apt-get" <<'EOF'
#!/usr/bin/env bash
printf '%s\n' "$1" >> "$APT_LOG"
if [[ "$1" == update ]]; then
    printf '%s\n' "$APT_UPDATE_OUTPUT"
    exit "$APT_UPDATE_STATUS"
fi
exit "$APT_INSTALL_STATUS"
EOF
export DPKG_AUDIT='' DPKG_CONFIGURE_STATUS=0 DPKG_LOG="$scratch/dpkg-calls"
cat > "$scratch/dpkg" <<'EOF'
#!/usr/bin/env bash
[[ "$1" == --audit ]] && printf '%s' "$DPKG_AUDIT"
if [[ "$1" == --configure ]]; then
    echo configure >> "$DPKG_LOG"
    exit "$DPKG_CONFIGURE_STATUS"
fi
exit 0
EOF
printf '#!/usr/bin/env bash\necho 0\n' > "$scratch/id"
chmod +x "$scratch/"{apt-get,clang-format,dpkg,dpkg-query,id}

output="$(CLAUDE_CODE_REMOTE=false bash "$setup")"
[[ -z "$output" && ! -e "$PACKAGE_LOG" ]]

output="$(CLAUDE_CODE_REMOTE=false bash "$setup" --cloud nlohmann-json3-dev)"
[[ "$output" == 'Cloud setup: packages present;'* ]]
grep -Fxq -- nlohmann-json3-dev "$PACKAGE_LOG"
if grep -Fxq -- --cloud "$PACKAGE_LOG"; then
    echo 'Cloud setup passed its --cloud option to the package manager.' >&2
    exit 1
fi

export PACKAGE_STATUS=''
output="$(CLAUDE_CODE_REMOTE=true bash "$setup")"
[[ "$output" == 'Cloud setup failed: missing build-essential '*"By hand: apt-get update && apt-get install "* ]]
[[ "$output" == *'tools/cloud_setup.sh --cloud in the environment'* ]]
[[ ! -e "$APT_LOG" && "$output" != *'Log: '* ]]

export CLANG_FORMAT_VERSION=0.0.0
printf '#!/usr/bin/env bash\necho "$UV_BIN"\n' > "$scratch/uv"
mkdir -p "$scratch/uv-bin"
chmod +x "$scratch/uv"
output="$(PACKAGE_STATUS='install ok installed' UV_BIN="$scratch/uv-bin" CLAUDE_CODE_REMOTE=true bash "$setup")"
[[ "$output" == 'Cloud setup failed: missing clang-format '*'By hand: uv tool install --force clang-format=='* ]]
export CLANG_FORMAT_VERSION="$(sed -n 's/^clang_format_version=//p' "$setup")"
rm "$scratch/uv"

if output="$(CLAUDE_CODE_REMOTE=false bash "$setup" --cloud)"; then
    echo 'Explicit cloud setup reported success after an apt failure.' >&2
    exit 1
fi
[[ "$output" == 'Cloud setup failed: apt-get did not install '* ]]

export APT_UPDATE_STATUS=100 APT_INSTALL_STATUS=0
export APT_UPDATE_OUTPUT="E: The repository 'https://download.docker.com/linux/ubuntu noble InRelease' is not signed."
rm -f "$APT_LOG"
output="$(CLAUDE_CODE_REMOTE=false bash "$setup" --cloud)"
[[ "$output" == 'Cloud setup: installed '*'; apt-get update exited 100; clang-format '* ]]
[[ "$(grep -c -x install "$APT_LOG")" -eq 2 ]]

export APT_INSTALL_STATUS=1
if output="$(CLAUDE_CODE_REMOTE=false bash "$setup" --cloud)"; then
    echo 'Explicit cloud setup reported success after a failed install.' >&2
    exit 1
fi
[[ "$output" == 'Cloud setup failed: apt-get did not install '*'; apt-get update exited 100. Log: '* ]]

export APT_UPDATE_STATUS=0 APT_INSTALL_STATUS=0
export APT_UPDATE_OUTPUT='W: Some index files failed to download. They have been ignored, or old ones used instead.'
output="$(CLAUDE_CODE_REMOTE=false bash "$setup" --cloud)"
[[ "$output" == 'Cloud setup: installed '*'; an apt index did not download; clang-format '* ]]

export APT_UPDATE_OUTPUT='' DPKG_AUDIT='The following packages are only half configured'
output="$(CLAUDE_CODE_REMOTE=false bash "$setup" --cloud)"
[[ "$output" == 'Cloud setup: installed '*'; clang-format '* ]]

export DPKG_CONFIGURE_STATUS=1
rm -f "$APT_LOG"
if output="$(CLAUDE_CODE_REMOTE=false bash "$setup" --cloud)"; then
    echo 'Explicit cloud setup reported success after dpkg --configure -a failed.' >&2
    exit 1
fi
[[ "$output" == 'Cloud setup failed: dpkg --configure -a failed, so apt-get did not install '*'By hand: dpkg --configure -a && '* ]]
[[ ! -e "$APT_LOG" ]]

export DPKG_CONFIGURE_STATUS=0 APT_UPDATE_STATUS=0 APT_INSTALL_STATUS=0 PACKAGE_STATUS=''
pinned="$(sed -n 's/^clang_format_version=//p' "$setup")"
export CLANG_FORMAT_VERSION=0.0.0 UV_LOG="$scratch/uv-calls" SUDO_LOG="$scratch/sudo-calls"
cat > "$scratch/uv" <<'EOF'
#!/usr/bin/env bash
printf '%s\n' "$*" >> "$UV_LOG"
[[ "$1 $2" == 'tool dir' ]] && echo "$UV_BIN"
exit 0
EOF
printf '#!/usr/bin/env bash\necho "$*" >> "$SUDO_LOG"\n"$@"\n' > "$scratch/sudo"
printf '#!/usr/bin/env bash\necho 1000\n' > "$scratch/id"
chmod +x "$scratch/"{uv,sudo,id}
rm -f "$APT_LOG" "$DPKG_LOG"
output="$(UV_BIN="$scratch/uv-bin" CLAUDE_CODE_REMOTE=true bash "$setup")"
[[ "$output" == 'Cloud setup failed: missing build-essential '*'; missing clang-format '"$pinned"'. By hand: '* ]]
[[ "$output" == *'By hand: sudo apt-get update && sudo apt-get install -y '*'; uv tool install --force clang-format=='* ]]
[[ ! -e "$APT_LOG" && ! -e "$DPKG_LOG" && ! -e "$SUDO_LOG" ]]
if grep -q '^tool install' "$UV_LOG"; then
    echo 'The hook ran uv tool install.' >&2
    exit 1
fi
printf '#!/usr/bin/env bash\necho 0\n' > "$scratch/id"
export CLANG_FORMAT_VERSION="$pinned"

export PACKAGE_STATUS='install ok installed'
output="$(MISSING_PACKAGE=nlohmann-json3-dev CLAUDE_CODE_REMOTE=true bash "$setup" nlohmann-json3-dev)"
[[ "$output" == 'Cloud setup failed: missing nlohmann-json3-dev. By hand: apt-get update && apt-get install -y --no-install-recommends nlohmann-json3-dev, or '* ]]
[[ ! -e "$APT_LOG" ]]

output="$(CLAUDE_CODE_REMOTE=true bash "$setup" nlohmann-json3-dev)"
[[ "$output" == "Cloud setup: packages present; clang-format $CLANG_FORMAT_VERSION present." ]]
[[ ! -e "$APT_LOG" && ! -e "$DPKG_LOG" ]]

mkdir -p "$scratch/uv-pinned"
mv "$scratch/clang-format" "$scratch/uv-pinned/clang-format"
printf '#!/usr/bin/env bash\necho "clang-format version 18.1.3"\n' > "$scratch/clang-format"
chmod +x "$scratch/clang-format"
env_file="$scratch/env-file"
: > "$env_file"
rm -f "$UV_LOG"
output="$(UV_BIN="$scratch/uv-pinned" CLAUDE_ENV_FILE="$env_file" CLAUDE_CODE_REMOTE=true bash "$setup")"
[[ "$output" == "Cloud setup: packages present; clang-format $CLANG_FORMAT_VERSION present." ]]
grep -Fxq "export PATH=\"$scratch/uv-pinned:\$PATH\"" "$env_file"
if grep -q '^tool install' "$UV_LOG"; then
    echo 'The hook ran uv tool install.' >&2
    exit 1
fi
mv "$scratch/uv-pinned/clang-format" "$scratch/clang-format"
