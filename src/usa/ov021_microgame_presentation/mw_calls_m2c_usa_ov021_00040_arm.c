/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadPhaseMeterTiles ov021_021ed160_usa_m2c
#define LoadTileResourceAt target_02008fac
#define gBgLayers target_021a0ad0
#define gMainBg1 target_021a0ae4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 LoadTileResourceAt();
extern M2C_UNK gBgLayers;
extern M2C_UNK gMainBg1;

void LoadPhaseMeterTiles(s32 arg0, s32 arg1) {
    s32 var_r2;

    var_r2 = (s32) (arg1 + ((u32) (arg1 >> 1) >> 0x1E)) >> 2;
    if (var_r2 > 3) {
        var_r2 = 3;
    }
    LoadTileResourceAt(&gMainBg1, 0, ((4 - var_r2) * 0x14) + (arg0 + 0x42764));
    M2C_FIELD(&gBgLayers, s8 *, 0x24) = 1;
}

