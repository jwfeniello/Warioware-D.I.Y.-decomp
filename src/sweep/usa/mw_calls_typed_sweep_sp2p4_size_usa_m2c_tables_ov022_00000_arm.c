/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSceneGraphicsResources ov022_021e8608_usa_m2c_tables_sweep_sp2p4_array7_s
#define LoadScreenTilemap target_02009380
#define RegisterPaletteFromData target_0200b2f4
#define RegisterTextureFromData target_0200b3cc
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define LoadCanvasCharFileWithFormat target_01ff8540
#define CopyTilesWithDefault target_01ff87cc
#define LoadTwoResources target_0200136c
#define CheckFileExistsWhenIdle target_0200604c
#define FillTilemapRange target_02008e20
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
M2C_UNK InitCanvasSurface();
M2C_UNK FillBufferRange();
M2C_UNK LoadCanvasCharFileWithFormat();
M2C_UNK CopyTilesWithDefault();
M2C_UNK LoadTwoResources();
M2C_UNK CheckFileExistsWhenIdle();
M2C_UNK FillTilemapRange();
M2C_UNK LoadScreenTilemap();
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0b5c;
extern M2C_UNK target_021ecf68;
extern M2C_UNK target_021ecf94;
extern M2C_UNK target_021ed340;
extern M2C_UNK target_021ed7d4;
extern M2C_UNK target_0221bf24;
extern M2C_UNK target_0221c3a0;
extern M2C_UNK target_0221c63c;
extern M2C_UNK target_0221c8e0;
s32 RegisterPaletteFromData();
s32 RegisterTextureFromData();

void LoadSceneGraphicsResources(void *arg0) {
    s32 var_r9;
    s32 var_r9_2;
    s32 var_r9_3;

    LoadTwoResources(&target_021ed7d4);
    var_r9 = 0;
    do {
        LoadCanvasCharFileWithFormat((var_r9 * 0x28) + (arg0 + 0x4230C), *(u32 *)((u8 *)&target_021ecf94 + ((var_r9 * 4))), 0, 0);
        var_r9 += 1;
    } while (var_r9 < 0xB);
    InitCanvasSurface(arg0 + 0x424C4, 1, 1);
    FillBufferRange(arg0 + 0x424C4, 0);
    var_r9_2 = 0;
    do {
        LoadScreenTilemap((var_r9_2 * 0x14) + (arg0 + 0x424EC), *(u32 *)((u8 *)&target_021ecf68 + ((var_r9_2 * 4))), 0, 0);
        var_r9_2 += 1;
    } while (var_r9_2 < 0xB);
    var_r9_3 = 0;
    do {
        LoadScreenTilemap((var_r9_3 * 0x14) + (arg0 + 0x425C8), *(u32 *)((u8 *)&target_021ed340 + ((var_r9_3 * 4))), 0, 0);
        var_r9_3 += 1;
    } while (var_r9_3 < 0x5F);
    CopyTilesWithDefault(arg0 + 0x424C4, 0x27, 0);
    FillTilemapRange(&target_021a0b5c, 0);
    M2C_FIELD(arg0, s32 *, 0x422EC) = RegisterPaletteFromData(arg0 + 0x422F4, &target_0221bf24, 0);
    M2C_FIELD(arg0, s32 *, 0x422F0) = RegisterTextureFromData(arg0 + 0x422F8, &target_0221c3a0, 0);
    M2C_FIELD(arg0, s32 *, 0x422FC) = RegisterPaletteFromData(arg0 + 0x42304, &target_0221c63c, 0);
    M2C_FIELD(arg0, s32 *, 0x42300) = RegisterTextureFromData(arg0 + 0x42308, &target_0221c8e0, 0);
    CheckFileExistsWhenIdle(&target_020ca010, 0x34);
}

