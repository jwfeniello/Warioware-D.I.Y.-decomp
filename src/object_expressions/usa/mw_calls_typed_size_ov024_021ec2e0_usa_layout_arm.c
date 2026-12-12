/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadScenePanelTiles ov024_021ec2e0_usa_layout
#define LoadTileResourceAt target_02008fac
#define LoadSceneBackgroundCharData target_02008a28
#define SetControlVisibility target_0200ea20
#define SetScenePanelVisibility target_021ef674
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


M2C_UNK LoadSceneBackgroundCharData();
M2C_UNK LoadTileResourceAt();
M2C_UNK SetControlVisibility();
M2C_UNK SetScenePanelVisibility();
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a0ae4;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021f04a8;

void LoadScenePanelTiles(void *arg0) {
    struct ObjectFields {
        u8 reserved_0[280412];
        s32 field_4475c;
        s32 field_44760;
        s32 field_44764;
    };

    s32 temp_r0;
    s32 temp_r0_2;
    s32 var_r4;

    var_r4 = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x10) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x10) & ~4);
    M2C_FIELD(&target_020c94f4, s32 *, 0x138) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x138) & ~4);
    do {
        SetControlVisibility((void *) ((var_r4 * 0x170) + (arg0 + 0x42D68)), 0);
        var_r4 += 1;
    } while (var_r4 < 3);
    SetControlVisibility(arg0 + 0x431B8, 0);
    LoadSceneBackgroundCharData(0x15, M2C_FIELD(&target_021f04a8, M2C_UNK **, 0x58), 0, 1);
    temp_r0 = ((struct ObjectFields *)arg0)->field_4475c;
    switch (temp_r0) {
    case 0:
        LoadTileResourceAt(&target_021a0ae4, 0, arg0 + 0x42A5C);
        break;
    case 1:
        LoadTileResourceAt(&target_021a0ae4, 0, arg0 + 0x42BB0);
        break;
    default:
        LoadTileResourceAt(&target_021a0ae4, 0, arg0 + 0x42C78);
        break;
    }
    LoadSceneBackgroundCharData(0x25, M2C_FIELD(&target_021f04a8, M2C_UNK **, 0xB8), 0, 1);
    temp_r0_2 = ((struct ObjectFields *)arg0)->field_4475c;
    switch (temp_r0_2) {
    case 0:
        LoadTileResourceAt(&target_021a0b34, 0, arg0 + 0x42AFC);
        break;
    case 1:
        LoadTileResourceAt(&target_021a0b34, 0, arg0 + 0x42BD8);
        break;
    default:
        LoadTileResourceAt(&target_021a0b34, 0, arg0 + 0x42CA0);
        break;
    }
    ((struct ObjectFields *)arg0)->field_44760 = -1;
    ((struct ObjectFields *)arg0)->field_44764 = -1;
    SetScenePanelVisibility(arg0, 0);
}

