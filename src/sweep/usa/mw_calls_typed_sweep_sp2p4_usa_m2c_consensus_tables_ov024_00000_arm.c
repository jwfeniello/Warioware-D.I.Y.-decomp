/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneTileGauge ov024_021ec474_usa_m2c_consensus_tables_sweep_sp2p4_array5
#define UpdateSceneTileGaugeReversed ov024_021ec710_usa_m2c_consensus_tables_sweep_sp2p4_array5
#define LoadTileResourceAt target_02008fac
#define LoadSceneBackgroundCharData target_02008a28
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
extern M2C_UNK target_021a0ae4;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021f0500;
extern M2C_UNK target_021f0560;
void LoadSceneBackgroundCharData(s32, u32 *, s32, s32);
void LoadTileResourceAt(void *, s32, void *);

void UpdateSceneTileGauge(void *arg0, s32 arg1) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r4;

    temp_r4 = arg1 >> 0xC;
    if (temp_r4 < 8) {
        LoadSceneBackgroundCharData(0x15, *(u32 *)((u8 *)&target_021f0500 + ((temp_r4 * 4))), 0, 1);
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x4475C);
        if ((temp_r0 == 0) || (temp_r4 >= 2)) {
            LoadTileResourceAt(&target_021a0ae4, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42A5C)));
        } else {
            switch (temp_r0) {
            case 0:
                LoadTileResourceAt(&target_021a0ae4, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42A5C)));
                break;
            case 1:
                LoadTileResourceAt(&target_021a0ae4, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42BB0)));
                break;
            default:
                LoadTileResourceAt(&target_021a0ae4, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42C78)));
                break;
            }
        }
    } else {
        M2C_FIELD(&target_020c94f4, s32 *, 0x10) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x10) & ~2);
    }
    if (temp_r4 < 9) {
        LoadSceneBackgroundCharData(0x25, *(u32 *)((u8 *)&target_021f0560 + ((temp_r4 * 4))), 0, 1);
        temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x4475C);
        if ((temp_r0_2 == 0) || (temp_r4 >= 8)) {
            LoadTileResourceAt(&target_021a0b34, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42AFC)));
        } else {
            switch (temp_r0_2) {
            case 0:
                LoadTileResourceAt(&target_021a0b34, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42AFC)));
                break;
            case 1:
                LoadTileResourceAt(&target_021a0b34, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42BD8)));
                break;
            default:
                LoadTileResourceAt(&target_021a0b34, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42CA0)));
                break;
            }
        }
    } else {
        M2C_FIELD(&target_020c94f4, s32 *, 0x138) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x138) & ~2);
    }
    M2C_FIELD(&target_020c94f4, s32 *, 0x10) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x10) & ~4);
    M2C_FIELD(&target_020c94f4, s32 *, 0x138) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x138) & ~4);
}

void UpdateSceneTileGaugeReversed(void *arg0, s32 arg1) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r4;

    temp_r4 = 0xA - (arg1 >> 0xC);
    if (temp_r4 < 8) {
        LoadSceneBackgroundCharData(0x15, *(u32 *)((u8 *)&target_021f0500 + ((temp_r4 * 4))), 0, 1);
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x4475C);
        if ((temp_r0 == 0) || (temp_r4 >= 2)) {
            LoadTileResourceAt(&target_021a0ae4, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42A5C)));
        } else {
            switch (temp_r0) {
            case 0:
                LoadTileResourceAt(&target_021a0ae4, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42A5C)));
                break;
            case 1:
                LoadTileResourceAt(&target_021a0ae4, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42BB0)));
                break;
            default:
                LoadTileResourceAt(&target_021a0ae4, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42C78)));
                break;
            }
        }
        M2C_FIELD(&target_020c94f4, s32 *, 0x10) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x10) | 2);
    } else {
        M2C_FIELD(&target_020c94f4, s32 *, 0x10) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x10) & ~2);
    }
    if (temp_r4 < 9) {
        LoadSceneBackgroundCharData(0x25, *(u32 *)((u8 *)&target_021f0560 + ((temp_r4 * 4))), 0, 1);
        temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x4475C);
        if ((temp_r0_2 == 0) || (temp_r4 >= 8)) {
            LoadTileResourceAt(&target_021a0b34, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42AFC)));
        } else {
            switch (temp_r0_2) {
            case 0:
                LoadTileResourceAt(&target_021a0b34, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42AFC)));
                break;
            case 1:
                LoadTileResourceAt(&target_021a0b34, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42BD8)));
                break;
            default:
                LoadTileResourceAt(&target_021a0b34, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42CA0)));
                break;
            }
        }
        M2C_FIELD(&target_020c94f4, s32 *, 0x138) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x138) | 2);
        return;
    }
    M2C_FIELD(&target_020c94f4, s32 *, 0x138) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x138) & ~2);
}

