/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadPaletteFile main_02007a58_usa_context
#define LoadPaletteFileForTarget main_02007f08_usa_context
#define LoadPaletteFileToBuffer target_02007a6c
#define LoadPaletteFileToTarget target_02007f28
/* NAMES END */
void LoadPaletteFileToBuffer();
void LoadPaletteFileToTarget();

/* Loads a palette file into a palette buffer `offset` bytes from its start,
 * from a file that is not compressed. */
void LoadPaletteFile(int palette, int path, int offset) {
    LoadPaletteFileToBuffer(palette, path, offset, 0, 0);
}

/* The same for the palette buffer a VRAM target uses (`palettes` is
 * gPalettes). */
void LoadPaletteFileForTarget(int palettes, int target, int path, int offset) {
    LoadPaletteFileToTarget(palettes, target, path, offset, 0, 0);
}
