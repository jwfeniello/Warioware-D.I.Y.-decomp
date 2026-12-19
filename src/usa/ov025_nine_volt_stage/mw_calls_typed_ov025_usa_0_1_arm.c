/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_OnResult ov025_021eb168_usa_typed
#define GetPaletteIndexForTarget target_02007eb0
#define LoadPaletteFromBuffer target_02007b0c
/* NAMES END */
extern int GetPaletteIndexForTarget();
extern unsigned int LoadPaletteFromBuffer();

/* Addresses as numbers, as the generated source had them: with symbols the
 * relocations would differ. */
#define PALETTES ((char *)(void *)0x21A0A6Cu)           /* gPalettes, 12 bytes each */
#define OPEN_MAIN_PALETTE ((void *)0x21F0B30u)          /* gNineVoltOpenMainPalette */
#define OPEN_SUB_PALETTE ((void *)0x21F0BACu)           /* gNineVoltOpenSubPalette */

/* onResult (slot 56): the palettes of the zoom pictures, for the way back out
 * of the block (NineVoltStage_UpdateResult). 20 and 36 are the main and the
 * sub engine's BGs. */
void NineVoltStage_OnResult()
{
    int palette;
    int subPalette;

    palette = GetPaletteIndexForTarget(20);
    LoadPaletteFromBuffer(PALETTES + 12 * palette, OPEN_MAIN_PALETTE, 0);
    subPalette = GetPaletteIndexForTarget(36);
    LoadPaletteFromBuffer(PALETTES + 12 * subPalette, OPEN_SUB_PALETTE, 0);
}
