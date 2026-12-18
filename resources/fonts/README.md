# Fonts

The font that Kinetra's text is baked from. `tools/make_font.py` reads it and writes the signed-distance-field atlas and its metric tables (`src/runtime/font_atlas.inc`, `include/kinetra/runtime/detail/font_metrics.inc`); nothing reads the font file at runtime ([tools](https://github.com/SMB-M87/Kinetra/wiki/Tools#make_fontpy)).

[Project overview](../../README.md#license) · [Runtime](https://github.com/SMB-M87/Kinetra/wiki/Engine-runtime-module)

## Files

| File | What it is |
| --- | --- |
| `Nunito-SemiBold.ttf` | Nunito SemiBold (weight 600), the static TrueType instance that Google Fonts serves (`fonts.gstatic.com/s/nunito/v32/`, fetched 2026-12-10). SHA-256 `1506fc96971e84d1a4ca89f0d1157a881b9ce217bbfa05d2b3c9e3c8f6723091`. Source project: [googlefonts/nunito](https://github.com/googlefonts/nunito), by Vernon Adams, Cyreal and Jacques Le Bailly |
| `OFL.txt` | The font's licence: the SIL Open Font License 1.1, copied from [google/fonts](https://github.com/google/fonts/blob/main/ofl/nunito/OFL.txt) |

## Licence

The SIL Open Font License 1.1 allows the font to be used, embedded and redistributed with software, also commercially, as long as the licence goes with it and the font itself is not sold alone. The atlas is a rendering of the unmodified font, so the font's name stays; Nunito declares no Reserved Font Name. A different font needs the same record: the file, where it came from, its hash and its licence.

## Why this font

Decided with the user on 2026-12-10 ([#285](https://github.com/SMB-M87/Kinetra/pull/285)), from mockups of four OFL faces: Nunito's rounded terminals suit the warm, cartoony direction of Kinetra-Lab's look, and it stays as legible as a neutral UI face in 12-pixel rows. The SemiBold weight keeps light text on dark panels solid at small sizes.
