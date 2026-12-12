/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadPhaseMeterTiles ov021_021ed160_usa_m2c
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


 LoadTileResourceAt();
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0ae4;

void LoadPhaseMeterTiles(s32 arg0, s32 arg1) {
    s32 var_r2;

    var_r2 = (s32) (arg1 + ((u32) (arg1 >> 1) >> 0x1E)) >> 2;
    if (var_r2 > 3) {
        var_r2 = 3;
    }
    LoadTileResourceAt(&target_021a0ae4, 0, ((4 - var_r2) * 0x14) + (arg0 + 0x42764));
    M2C_FIELD(&target_021a0ad0, s8 *, 0x24) = 1;
}

