/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadMenuSceneScreenResources ov004_021e30c0_usa_m2c_tables_sweep_sp2p4_array23_s
#define LoadScreenTilemap target_02009380
#define LoadTwoResources target_0200136c
#define LoadSceneResourceDefault target_02007a58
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
M2C_UNK LoadTwoResources();
M2C_UNK LoadSceneResourceDefault();
M2C_UNK LoadScreenTilemap();
extern M2C_UNK target_021eb760;
extern M2C_UNK target_021eb818;
extern M2C_UNK target_021eb838;
extern M2C_UNK target_021eb998;
extern M2C_UNK target_021eb9a8;
extern M2C_UNK target_021eb9b8;
extern M2C_UNK target_021eb9c8;
extern M2C_UNK target_021eb9d8;
extern M2C_UNK target_021eb9ec;
extern M2C_UNK target_021eba20;
extern M2C_UNK target_021eba4c;
extern M2C_UNK target_021f0db8;
extern M2C_UNK target_021f1030;
extern M2C_UNK target_021f103c;
extern M2C_UNK target_021f1050;
extern M2C_UNK target_021f1064;
extern M2C_UNK target_021f107c;

void LoadMenuSceneScreenResources(void *arg0) {
    s32 var_r9;
    s32 var_r9_10;
    s32 var_r9_11;
    s32 var_r9_2;
    s32 var_r9_3;
    s32 var_r9_4;
    s32 var_r9_5;
    s32 var_r9_6;
    s32 var_r9_7;
    s32 var_r9_8;
    s32 var_r9_9;

    LoadTwoResources(&target_021f1030);
    LoadScreenTilemap(arg0 + 0x30C4, &target_021f103c, 0, 0);
    LoadScreenTilemap(arg0 + 0x30D8, &target_021f1050, 0, 0);
    LoadTwoResources(&target_021f0db8);
    var_r9 = 0;
    do {
        LoadScreenTilemap((var_r9 * 0x14) + (arg0 + 0x2C50), *(u32 *)((u8 *)&target_021eb9ec + ((var_r9 * 4))), 0, 0);
        var_r9 += 1;
    } while (var_r9 < 5);
    var_r9_2 = 0;
    do {
        LoadScreenTilemap((var_r9_2 * 0x14) + (arg0 + 0x2CB4), *(u32 *)((u8 *)&target_021eb9c8 + ((var_r9_2 * 4))), 0, 0);
        var_r9_2 += 1;
    } while (var_r9_2 < 4);
    var_r9_3 = 0;
    do {
        LoadScreenTilemap((var_r9_3 * 0x14) + (arg0 + 0x2D04), *(u32 *)((u8 *)&target_021eb818 + ((var_r9_3 * 4))), 0, 0);
        var_r9_3 += 1;
    } while (var_r9_3 < 2);
    var_r9_4 = 0;
    do {
        LoadScreenTilemap((var_r9_4 * 0x14) + (arg0 + 0x2D2C), *(u32 *)((u8 *)&target_021eb9d8 + ((var_r9_4 * 4))), 0, 0);
        var_r9_4 += 1;
    } while (var_r9_4 < 5);
    var_r9_5 = 0;
    do {
        LoadScreenTilemap((var_r9_5 * 0x14) + (arg0 + 0x2D90), *(u32 *)((u8 *)&target_021eb9b8 + ((var_r9_5 * 4))), 0, 0);
        var_r9_5 += 1;
    } while (var_r9_5 < 4);
    var_r9_6 = 0;
    do {
        LoadScreenTilemap((var_r9_6 * 0x14) + (arg0 + 0x2DE0), *(u32 *)((u8 *)&target_021eb838 + ((var_r9_6 * 4))), 0, 0);
        var_r9_6 += 1;
    } while (var_r9_6 < 2);
    var_r9_7 = 0;
    do {
        LoadScreenTilemap((var_r9_7 * 0x14) + (arg0 + 0x2E08), *(u32 *)((u8 *)&target_021eb998 + ((var_r9_7 * 4))), 0, 0);
        var_r9_7 += 1;
    } while (var_r9_7 < 4);
    var_r9_8 = 0;
    do {
        LoadScreenTilemap((var_r9_8 * 0x14) + (arg0 + 0x2E58), *(u32 *)((u8 *)&target_021eba20 + ((var_r9_8 * 4))), 0, 0);
        var_r9_8 += 1;
    } while (var_r9_8 < 0xB);
    var_r9_9 = 0;
    do {
        LoadScreenTilemap((var_r9_9 * 0x14) + (arg0 + 0x2F34), *(u32 *)((u8 *)&target_021eb760 + ((var_r9_9 * 4))), 0, 0);
        var_r9_9 += 1;
    } while (var_r9_9 < 2);
    var_r9_10 = 0;
    do {
        LoadScreenTilemap((var_r9_10 * 0x14) + (arg0 + 0x2F5C), *(u32 *)((u8 *)&target_021eba4c + ((var_r9_10 * 4))), 0, 0);
        var_r9_10 += 1;
    } while (var_r9_10 < 0xE);
    var_r9_11 = 0;
    do {
        LoadScreenTilemap((var_r9_11 * 0x14) + (arg0 + 0x3074), *(u32 *)((u8 *)&target_021eb9a8 + ((var_r9_11 * 4))), 0, 0);
        var_r9_11 += 1;
    } while (var_r9_11 < 4);
    LoadSceneResourceDefault(arg0 + 0x313C, &target_021f1064, 0);
    LoadSceneResourceDefault(arg0 + 0x3148, &target_021f107c, 0);
}

