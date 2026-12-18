# Generated OpenGL and OpenGL ES loader headers

This directory contains the generated GLAD header used by the optional SDL2/OpenGL runtime. It was generated with the `gl` and `gles2` APIs (among others), so one header serves both the OpenGL 3.3 core path and the OpenGL ES 3.0 path (`KINETRA_GLES3`).

## Table of contents

- [Contents](#contents)
- [Integration and maintenance](#integration-and-maintenance)

[Project overview](../../README.md) · [Documentation index](https://github.com/SMB-M87/Kinetra/wiki/Home)

## Contents

[glad.h](glad.h) declares OpenGL types, constants and loaded function pointers. Its generation metadata is embedded at the top of the file. The matching implementation is [src/glad.c](../../src/glad.c).

## Integration and maintenance

The [runtime implementation](https://github.com/SMB-M87/Kinetra/wiki/Engine-runtime-module) uses GLAD to access OpenGL entry points. The header includes [KHR platform definitions](../KHR/README.md). These backend details are kept out of the [public Kinetra headers](../kinetra/).

Preserve generated code and embedded licenses. This README documents the bundled files without changing them.
