/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSceneSpriteFrames_ov021 ov021_021e9708_usa_m2c_consensus_tables_sweep_sp2p4_array5_s
#define LoadSceneTileSprites ov021_021e98c8_usa_m2c_consensus_tables_sweep_sp2p4_array5_s
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadScenePaletteData target_02007bac
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021ed694;
extern M2C_UNK target_021ed760;
extern M2C_UNK target_021ed858;
extern M2C_UNK target_021eedd8;
s32 GetSpriteShapeSizeIndex(s32);
u32 LoadScenePaletteData(void *, void *, s32, s32, u32);
void LoadSceneBackgroundCharData(s32, u32 *, s32, s32);
void LoadTileResourceAt(void *, s32, void *);

void LoadSceneSpriteFrames_ov021(s32 arg0, s32 arg1) {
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
            M2C_FIELD(&target_020c94f4, s32 *, 0x10) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x10) & ~4);
        } else {
            LoadScenePaletteData((void *) ((0xC * GetSpriteShapeSizeIndex(0x14)) + (s32) &target_021a0a6c), &target_021eedd8, 0, 0, 0x40U);
            LoadSceneBackgroundCharData(0x16, *(u32 *)((u8 *)&target_021ed858 + ((var_r4 * 4))), 0, 1);
            LoadTileResourceAt(&target_021a0af8, 0, (void *) ((var_r4 * 0x14) + (arg0 + 0x4269C)));
        }
        if (var_r5 >= 0) {
            LoadScenePaletteData((void *) ((0xC * GetSpriteShapeSizeIndex(0x24)) + (s32) &target_021a0a6c), &target_021eedd8, 0, 0, 0x40U);
            LoadSceneBackgroundCharData(0x26, *(u32 *)((u8 *)&target_021ed760 + ((var_r5 * 4))), 0, 1);
            LoadTileResourceAt(&target_021a0b48, 0, (void *) ((var_r5 * 0x14) + (arg0 + 0x42714)));
        }
    }
}

void LoadSceneTileSprites(s32 arg0, s32 arg1) {
    s32 temp_r1;
    s32 var_r4;
    s32 var_r5;

    temp_r1 = 0xA - (arg1 >> 0xC);
    var_r4 = temp_r1 - 1;
    if (var_r4 < 0) {
        var_r4 = 0;
    }
    var_r5 = temp_r1 - 6;
    if (var_r5 >= 4) {
        var_r5 = 3;
    }
    if (var_r4 >= 6) {
        M2C_FIELD(&target_020c94f4, s32 *, 0x10) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x10) & ~4);
    } else {
        M2C_FIELD(&target_020c94f4, s32 *, 0x10) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x10) | 4);
        LoadScenePaletteData((void *) ((0xC * GetSpriteShapeSizeIndex(0x14)) + (s32) &target_021a0a6c), &target_021eedd8, 0, 0, 0x40U);
        LoadSceneBackgroundCharData(0x16, *(u32 *)((u8 *)&target_021ed858 + ((var_r4 * 4))), 0, 1);
        LoadTileResourceAt(&target_021a0af8, 0, (void *) ((var_r4 * 0x14) + (arg0 + 0x4269C)));
    }
    if (var_r5 >= 0) {
        LoadScenePaletteData((void *) ((0xC * GetSpriteShapeSizeIndex(0x24)) + (s32) &target_021a0a6c), &target_021eedd8, 0, 0, 0x40U);
        LoadSceneBackgroundCharData(0x26, *(u32 *)((u8 *)&target_021ed760 + ((var_r5 * 4))), 0, 1);
        LoadTileResourceAt(&target_021a0b48, 0, (void *) ((var_r5 * 0x14) + (arg0 + 0x42714)));
        return;
    }
    LoadScenePaletteData((void *) ((0xC * GetSpriteShapeSizeIndex(0x24)) + (s32) &target_021a0a6c), M2C_FIELD(&target_021ed694, void **, 0x190), 0, 0, 0x40U);
    LoadSceneBackgroundCharData(0x26, M2C_FIELD(&target_021ed694, u32 **, 0x148), 0, 1);
    LoadTileResourceAt(&target_021a0b48, 0, arg0 + 0x42520);
}

