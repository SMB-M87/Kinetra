#!/usr/bin/env bash
# Prepares a cloud session on Ubuntu to build, test and format-check Kinetra as CI
# does: the Debian and Ubuntu packages of https://github.com/SMB-M87/Kinetra/wiki/Work-development#dependencies-and-options and
# CI's clang-format version. A cloud environment's setup script runs it with --cloud to
# install them once per container image; .claude/settings.json runs it as a SessionStart
# hook, and Kinetra-Lab's tools/cloud_setup.sh with Lab's own package, to check that they
# are there. See https://github.com/SMB-M87/Kinetra/wiki/Tools#cloud_setupsh.
#
# Usage: tools/cloud_setup.sh [--cloud] [extra apt package...]
#   With --cloud: installs only the missing tools and packages, and exits 1 on failure.
#   In a Claude Code cloud session (CLAUDE_CODE_REMOTE=true) without --cloud: installs
#   nothing, names what is missing with the command that installs it, and exits 0 so the
#   hook delivers the line. Elsewhere: does nothing. Prints one status line when active.
#   The output of apt and uv goes to the log it names.
set -uo pipefail

install=false
if [[ "${1:-}" == "--cloud" ]]; then
    install=true
    shift
elif [[ "${CLAUDE_CODE_REMOTE:-}" != "true" ]]; then
    exit 0
fi

# The Debian and Ubuntu package set of https://github.com/SMB-M87/Kinetra/wiki/Work-development, which CI's Ubuntu run installs
# too (with git and ca-certificates, which a cloud session already has). Change all three
# together.
packages=(build-essential cmake ninja-build ccache libsdl2-dev libgl-dev libegl-dev
    libgl1-mesa-dri libegl-mesa0 "$@")
# Match CLANG_FORMAT_VERSION in both CI workflows. CI and cloud sessions install the same
# PyPI release so formatting is consistent across environments.
clang_format_version=23.1.5
log="${TMPDIR:-/tmp}/kinetra-cloud-setup.log"

as_root=()
if [[ "$(id -u)" -ne 0 ]]; then
    as_root=(sudo -n)
fi
failures=()
report=()
advice=()

missing=()
for package in "${packages[@]}"; do
    status="$(dpkg-query -W -f='${Status}' "$package" 2> /dev/null)"
    [[ "$status" == "install ok installed" ]] || missing+=("$package")
done
if [[ ${#missing[@]} -eq 0 ]]; then
    report+=("packages present")
elif [[ "$install" != "true" ]]; then
    failures+=("missing ${missing[*]}")
    sudo=""
    [[ "$(id -u)" -ne 0 ]] && sudo="sudo "
    advice+=("${sudo}apt-get update && ${sudo}apt-get install -y --no-install-recommends ${missing[*]}, or tools/cloud_setup.sh --cloud in the environment's setup script")
else
    # dpkg left halfway, by the hook's limit or a VM reclaimed during an install, would make
    # every later install fail until it is configured. When configuring fails too, apt cannot
    # install either, so the line names dpkg rather than apt.
    configured=true
    if [[ -n "$(dpkg --audit 2> /dev/null)" ]]; then
        "${as_root[@]}" env DEBIAN_FRONTEND=noninteractive dpkg --configure -a >> "$log" 2>&1 ||
            configured=false
    fi
    if [[ "$configured" != "true" ]]; then
        failures+=("dpkg --configure -a failed, so apt-get did not install ${missing[*]}")
        advice+=("dpkg --configure -a && apt-get update && apt-get install --no-install-recommends ${missing[*]}")
    else
        # A failed index update stops nothing, and that is wanted here: the cloud image also
        # lists sources outside Ubuntu's archive (download.docker.com), while every package
        # this script installs is in the archive. apt-get update exits 0 when an index does
        # not download, and 100 when a source is refused (an expired or missing key); either
        # way the other indexes are current, so the install still runs and decides, and the
        # update's failure goes into the line. CI's Ubuntu step can fail on it instead
        # (APT::Update::Error-Mode=any), because its container lists only Ubuntu's sources and
        # falls back to the image's.
        update_output="$(timeout -k 10 120 "${as_root[@]}" apt-get update -q 2>&1)"
        update_status=$?
        printf '%s\n' "$update_output" >> "$log"
        index_note=""
        if [[ $update_status -ne 0 ]]; then
            index_note="apt-get update exited $update_status"
        elif grep -q -E '^[WE]: (Failed to fetch|Some index files failed to download)' <<< "$update_output"; then
            index_note="an apt index did not download"
        fi
        # Only the downloads get a time limit: a stalled mirror would otherwise hold the
        # session's start until the hook's own limit, while stopping dpkg halfway would break
        # the next run.
        if timeout -k 10 300 "${as_root[@]}" apt-get install -y -q --no-install-recommends \
            --download-only "${missing[@]}" >> "$log" 2>&1 &&
            "${as_root[@]}" env DEBIAN_FRONTEND=noninteractive apt-get install -y -q \
                --no-install-recommends "${missing[@]}" >> "$log" 2>&1; then
            report+=("installed ${missing[*]}")
            [[ -z "$index_note" ]] || report+=("$index_note")
        else
            failures+=("apt-get did not install ${missing[*]}")
            [[ -z "$index_note" ]] || failures+=("$index_note")
            advice+=("apt-get update && apt-get install --no-install-recommends ${missing[*]}")
        fi
    fi
fi

# Sets $found to the version line of the clang-format at $1, or of the one PATH finds.
version_of() {
    hash -r
    found="$("${1:-clang-format}" --version 2> /dev/null)"
}
wanted="clang-format version $clang_format_version"
version_of
if [[ "$found" == *"$wanted"* ]]; then
    report+=("clang-format $clang_format_version present")
elif ! command -v uv > /dev/null; then
    failures+=("uv is missing, so clang-format $clang_format_version is not installed")
    advice+=("pip install clang-format==$clang_format_version into a virtual environment")
elif ! bin="$(uv tool dir --bin 2>> "$log")" || [[ -z "$bin" ]]; then
    failures+=("uv names no tool directory, so clang-format $clang_format_version is not installed")
    advice+=("pip install clang-format==$clang_format_version into a virtual environment")
else
    # A resumed session may have the pinned version in uv's directory while the hook's PATH
    # finds Ubuntu's first; install only when uv's own copy is missing or another version.
    version_of "$bin/clang-format"
    action=""
    if [[ "$found" == *"$wanted"* ]]; then
        action="clang-format $clang_format_version present"
    elif [[ "$install" != "true" ]]; then
        failures+=("missing clang-format $clang_format_version")
        advice+=("uv tool install --force clang-format==$clang_format_version")
    elif timeout -k 10 120 uv tool install --force "clang-format==$clang_format_version" \
        >> "$log" 2>&1; then
        action="installed clang-format $clang_format_version"
    else
        failures+=("uv did not install clang-format $clang_format_version")
        advice+=("uv tool install --force clang-format==$clang_format_version")
    fi
    if [[ -n "$action" ]]; then
        version_of
        # Ubuntu's clang-format in /usr/bin must not win over the pinned one.
        if [[ "$found" != *"$wanted"* && -n "${CLAUDE_ENV_FILE:-}" ]]; then
            line="export PATH=\"$bin:\$PATH\""
            grep -q -x -F -e "$line" "$CLAUDE_ENV_FILE" 2> /dev/null || echo "$line" >> "$CLAUDE_ENV_FILE"
            PATH="$bin:$PATH"
            version_of
        fi
        if [[ "$found" == *"$wanted"* ]]; then
            report+=("$action")
        else
            failures+=("clang-format $clang_format_version is in $bin, but PATH finds another first")
            advice+=("put $bin first on PATH")
        fi
    fi
fi

# Joins the arguments with "; ".
join() {
    local IFS=$'\x1f'
    local joined="$*"
    echo "${joined//$'\x1f'/; }"
}
if [[ ${#failures[@]} -eq 0 ]]; then
    echo "Cloud setup: $(join "${report[@]}")."
else
    # The hook installs nothing, so it writes no log to point at.
    log_note=""
    [[ "$install" == "true" ]] && log_note=" Log: $log."
    echo "Cloud setup failed: $(join "${failures[@]}").$log_note By hand: $(join "${advice[@]}")."
    if [[ "$install" == "true" ]]; then
        exit 1
    fi
fi
exit 0
