# Comments of tools/tests/check_cloud_setup.sh

Raw material, not published: the comments removed from `tools/tests/check_cloud_setup.sh` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 24

````bash
# apt-get logs its subcommand; update prints APT_UPDATE_OUTPUT. Each step exits with its
````

Before: `export APT_LOG="$scratch/apt" APT_UPDATE_STATUS=1 APT_UPDATE_OUTPUT='' APT_INSTALL_STATUS=1`

## Line 25

````bash
# status variable, failing by default.
````

Before: `export APT_LOG="$scratch/apt" APT_UPDATE_STATUS=1 APT_UPDATE_OUTPUT='' APT_INSTALL_STATUS=1`

## Line 36

````bash
# dpkg --audit prints DPKG_AUDIT, a half-configured package when set; --configure -a exits
````

Before: `export DPKG_AUDIT='' DPKG_CONFIGURE_STATUS=0 DPKG_LOG="$scratch/dpkg-calls"`

## Line 37

````bash
# with DPKG_CONFIGURE_STATUS and is logged in DPKG_LOG.
````

Before: `export DPKG_AUDIT='' DPKG_CONFIGURE_STATUS=0 DPKG_LOG="$scratch/dpkg-calls"`

## Line 62

````bash
# In a cloud session without --cloud the hook only checks: it names what is missing and how to
````

Before: `export PACKAGE_STATUS=''`

## Line 63

````bash
# install it, runs no package manager, and exits 0 (#434).
````

Before: `export PACKAGE_STATUS=''`

## Line 85

````bash
# A third-party source that apt-get update refuses (exit 100) does not stop the install,
````

Before: `export APT_UPDATE_STATUS=100 APT_INSTALL_STATUS=0`

## Line 86

````bash
# which decides; the line names the update's status (Kinetra-Lab #254).
````

Before: `export APT_UPDATE_STATUS=100 APT_INSTALL_STATUS=0`

## Line 101

````bash
# An index that does not download stops nothing either, with apt-get update's exit 0.
````

Before: `export APT_UPDATE_STATUS=0 APT_INSTALL_STATUS=0`

## Line 107

````bash
# A half-configured dpkg is configured first; when that fails, the line names dpkg, not apt,
````

Before: `export APT_UPDATE_OUTPUT='' DPKG_AUDIT='The following packages are only half configured'`

## Line 108

````bash
# and apt is not run.
````

Before: `export APT_UPDATE_OUTPUT='' DPKG_AUDIT='The following packages are only half configured'`

## Line 122

````bash
# The hook installs nothing in any state, with root or without (#434): a half-configured dpkg
````

Before: `export DPKG_CONFIGURE_STATUS=0 APT_UPDATE_STATUS=0 APT_INSTALL_STATUS=0 PACKAGE_STATUS=''`

## Line 123

````bash
# is not configured, sudo is not run, uv installs nothing, and the line names everything that
````

Before: `export DPKG_CONFIGURE_STATUS=0 APT_UPDATE_STATUS=0 APT_INSTALL_STATUS=0 PACKAGE_STATUS=''`

## Line 124

````bash
# is missing with its command.
````

Before: `export DPKG_CONFIGURE_STATUS=0 APT_UPDATE_STATUS=0 APT_INSTALL_STATUS=0 PACKAGE_STATUS=''`

## Line 149

````bash
# Lab's hook passes its own package: the hook names exactly that one when only it is missing.
````

Before: `export PACKAGE_STATUS='install ok installed'`

## Line 155

````bash
# With everything present the hook reports so, succeeds, and touches no installer.
````

Before: `output="$(CLAUDE_CODE_REMOTE=true bash "$setup" nlohmann-json3-dev)"`

## Line 160

````bash
# The pinned clang-format in uv's directory while PATH finds another first: the hook still puts
````

Before: `mkdir -p "$scratch/uv-pinned"`

## Line 161

````bash
# uv's directory first on PATH for the session, as https://github.com/SMB-M87/Kinetra/wiki/Tools#cloud_setupsh promises.
````

Before: `mkdir -p "$scratch/uv-pinned"`
