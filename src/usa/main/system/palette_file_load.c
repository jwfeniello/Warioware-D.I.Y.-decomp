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
