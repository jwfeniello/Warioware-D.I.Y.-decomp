/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_UpdateCommand ov021_021e9708_usa_m2c_tables_sweep_sp2p4_array5_s
#define LoadPaletteFromMemory target_02007bac
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
#define gScreens target_020c94f4
#define gPalettes target_021a0a6c
#define gMonaZoomPalette target_021eedd8
#define GetPaletteIndexForTarget target_02007eb0
#define gMonaZoomTopChars target_021ed760
#define gMonaZoomBottomChars target_021ed858
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK LoadPaletteFromMemory();
M2C_UNK LoadSceneBackgroundCharData();
M2C_UNK LoadTileResourceAt();
extern M2C_UNK gScreens;
extern M2C_UNK gPalettes;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b48;
extern M2C_UNK gMonaZoomTopChars;
extern M2C_UNK gMonaZoomBottomChars;
extern M2C_UNK gMonaZoomPalette;
s32 GetPaletteIndexForTarget();

void MonaStage_UpdateCommand(s32 arg0, s32 arg1) {
    s32 temp_r0;
    s32 var_r4;
    s32 var_r5;

    if ((arg1 >= 0) && (arg1 <= 0xA000)) {
        temp_r0 = arg1 >> 0xC;
        var_r4 = temp_r0 - 1;
        if (var_r4 < 0) {
            var_r4 = 0;
        }
        var_r5 = temp_r0 - 6;
        if (var_r5 >= 4) {
            var_r5 = 3;
        }
        if (var_r4 >= 6) {
            M2C_FIELD(&gScreens, s32 *, 0x10) = (s32) (M2C_FIELD(&gScreens, s32 *, 0x10) & ~4);
        } else {
            LoadPaletteFromMemory((0xC * GetPaletteIndexForTarget(0x14)) + (s32) &gPalettes, &gMonaZoomPalette, 0, 0, 0x40);
            LoadSceneBackgroundCharData(0x16, *(u32 *)((u8 *)&gMonaZoomBottomChars + ((var_r4 * 4))), 0, 1);
            LoadTileResourceAt(&target_021a0af8, 0, (void *) ((var_r4 * 0x14) + (arg0 + 0x4269C)));
        }
        if (var_r5 >= 0) {
            LoadPaletteFromMemory((0xC * GetPaletteIndexForTarget(0x24)) + (s32) &gPalettes, &gMonaZoomPalette, 0, 0, 0x40);
            LoadSceneBackgroundCharData(0x26, *(u32 *)((u8 *)&gMonaZoomTopChars + ((var_r5 * 4))), 0, 1);
            LoadTileResourceAt(&target_021a0b48, 0, (void *) ((var_r5 * 0x14) + (arg0 + 0x42714)));
        }
    }
}

