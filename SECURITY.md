# Security policy

How to report a vulnerability in Kinetra without making it public.

## Table of contents

- [Report a vulnerability](#report-a-vulnerability)
- [What is in scope](#what-is-in-scope)

[Project overview](README.md) · [Documentation index](https://github.com/SMB-M87/Kinetra/wiki/Home)

## Report a vulnerability

Report it privately through the repository's **Security** tab, *Report a vulnerability*, which opens a draft advisory that only the maintainers see. Do not open a public issue, discussion or pull request for it. Until private reporting is switched on ([SMB-M87/Kinetra#226](https://github.com/SMB-M87/Kinetra/issues/226)), open an issue that only asks for a private channel, without the details.

Say what is affected (commit or release, platform), how to reproduce it and what an attacker gains. Reports are answered as soon as possible; this is a project of one maintainer, without a guaranteed response time.

## What is in scope

- The engine's code in this repository: the simulation library, the runtime, the launcher library, and how they handle input they did not create, such as files and command-line arguments.
- The workflows in `.github/workflows/` and the scripts in `tools/` they run.

Applications, their file formats and the Windows release zip are in [Kinetra-Lab](https://github.com/SMB-M87/Kinetra-Lab/blob/main/SECURITY.md).
