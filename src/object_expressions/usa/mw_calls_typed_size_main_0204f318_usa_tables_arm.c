/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSceneScriptTilemap main_0204f318_usa_tables
#define LoadScreenTilemap target_02009380
#define LoadTwoResources target_0200136c
#define FillTilemapRange target_02008e20
#define FillTileGrid target_020095d4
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


extern M2C_UNK target_020b86a8;
extern M2C_UNK target_020b86c4;
extern M2C_UNK target_020b86c8;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021a0b34;
extern s32 target_020c2ce8;
extern s32 target_021a0ad0;
extern s32 target_021a0b20;
void LoadTwoResources(M2C_UNK *);
void FillTilemapRange(void *, u16);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
void FillTileGrid(void *, s32);

void LoadSceneScriptTilemap(void *arg0, u32 arg1, u8 arg2, u8 arg3) {
    M2C_UNK *var_r4;
    s32 *var_r1;
    s32 *var_r6;
    s32 temp_r6;

    LoadTwoResources(&target_020c2ce8);
    if (arg1 != 0) {
        var_r4 = &target_021a0b34;
        var_r6 = &target_021a0b20;
    } else {
        var_r4 = &target_021a0b0c;
        var_r6 = &target_021a0ad0;
    }
    if ((arg2 == 0) || ((u32) arg2 > 2U)) {
        FillTilemapRange(var_r4, 0U);
        if (arg1 != 0) {
            var_r1 = M2C_FIELD(&target_020b86a8, s32 **, 8);
        } else {
            var_r1 = M2C_FIELD(&target_020b86a8, s32 **, 0);
        }
        LoadScreenTilemap(var_r6, var_r1, 0, 0);
        return;
    }
    LoadScreenTilemap(var_r6, M2C_FIELD(&target_020b86a8, s32 **, 4), 0, 0);
    LoadTwoResources(&target_020c2ce8);
    temp_r6 = (arg2 - 1) * 0xC;
    LoadScreenTilemap(var_r4, *(u32 *)((u8 *)&target_020b86c4 + (temp_r6)), 0, 0);
    if (*(s16 *)((u8 *)&target_020b86c8 + (temp_r6)) != -1) {
        return;
    }
    FillTileGrid(var_r4, (s32) arg3);
}

