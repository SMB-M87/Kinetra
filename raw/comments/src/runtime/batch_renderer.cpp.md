# Comments of src/runtime/batch_renderer.cpp

Raw material, not published: the comments removed from `src/runtime/batch_renderer.cpp` at `f4c327b` (SMB-M87/Kinetra#438).
A page issue explains what still matters on a wiki page and then deletes this file.

## Line 13

````cpp
// The one line in which the shaders differ per build: GLSL 3.30 for OpenGL 3.3 core, GLSL ES
````

Before: `#ifdef KINETRA_GLES3`

## Line 14

````cpp
// 3.00 with KINETRA_GLES3. The bodies keep to the subset both share, and each declares
````

Before: `#ifdef KINETRA_GLES3`

## Line 15

````cpp
// `precision highp float;`, which ES fragment shaders need and GLSL 3.30 accepts and ignores.
````

Before: `#ifdef KINETRA_GLES3`

## Line 22

````cpp
/// Compiles `source`, a shader body without its `#version` line, for this build's context.
````

Before: `GLuint shader(GLenum type, const char *source) {`

## Line 67

````cpp
// The glyph shader turns the atlas's distance into coverage: the edge is at 128 / 255, and
````

Before: `constexpr const char *glyph_vertex_shader = R"(precision highp float;`

## Line 68

````cpp
// fwidth() makes the soft band one drawable pixel wide at any scale.
````

Before: `constexpr const char *glyph_vertex_shader = R"(precision highp float;`

## Line 97

````cpp
// namespace
````

Before: `BatchRenderer::BatchRenderer() {`

## Line 190

````cpp
// The caller falls back to the bitmap font; the error text has no reader here.
````

Before: `glyphs_failed_ = true;`

## Line 208

````cpp
// Leave the shape batch's vertex array bound, as before.
````

Before: `while (glGetError() != GL_NO_ERROR) {`

## Line 210

````cpp
// An error left pending by an earlier call is not the upload's; read it off first, so the
````

Before: `while (glGetError() != GL_NO_ERROR) {`

## Line 211

````cpp
// check after the upload sees only its own.
````

Before: `while (glGetError() != GL_NO_ERROR) {`

## Line 221

````cpp
// Rows of one byte per texel have no padding.
````

Before: `glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, font_atlas_width, font_atlas_height, 0, GL_RED, GL_UNSIGNED_BYTE,`

## Line 253

````cpp
// The shader compares stored distances: one atlas pixel is 127 / spread steps of 1 / 255.
````

Before: `glUniform1f(outline_width_, outline_pixels_ * 127.f / static_cast<float>(font_spread) / 255.f);`

## Line 269

````cpp
// A quad from the vertex ID keeps texture coordinates out of the shape batch.
````

Before: `image_program_ = shader_program(R"(precision highp float;`

## Line 288

````cpp
// Flush first: pending glyphs bind the atlas to the unit the image samples.
````

Before: `flush();`

## Line 302

````cpp
// The shader's sampler uses the default unit, zero.
````

Before: `if (uploaded_image_.lock() == image) {`

## Line 307

````cpp
// Report a pending error before mutating the texture so it cannot be mistaken for
````

Before: `if (const auto error = glGetError(); error != GL_NO_ERROR)`

## Line 308

````cpp
// an upload failure after the cached pixels have already changed.
````

Before: `if (const auto error = glGetError(); error != GL_NO_ERROR)`

## Line 331

````cpp
// namespace kinetra::detail
````
