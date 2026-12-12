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
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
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

