/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadMenuSlotTilemap ov002_021e74ac_usa_m2c_consensus_tables_sweep_sp2p4_array1
#define LoadTwoResources target_0200136c
#define ReleaseTileBuffer target_02008dec
#define LoadScreenTilemap target_02009380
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
extern M2C_UNK target_021ed34c;
extern s32 target_021a2c04;
extern s32 target_021f2414;
void LoadTwoResources(M2C_UNK *);
void ReleaseTileBuffer(void *);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);

void LoadMenuSlotTilemap(void *arg0, s32 arg1) {
    s32 var_r4;

    var_r4 = arg1;
    LoadTwoResources(&target_021f2414);
    if ((var_r4 == 1) && (target_021a2c04 == 2)) {
        var_r4 = 3;
    }
    if (var_r4 < 0) {
        return;
    }
    if (var_r4 >= 4) {
        return;
    }
    ReleaseTileBuffer(arg0 + 0x2714);
    LoadScreenTilemap(arg0 + 0x2714, *(u32 *)((u8 *)&target_021ed34c + ((var_r4 * 4))), 0, 0);
}

