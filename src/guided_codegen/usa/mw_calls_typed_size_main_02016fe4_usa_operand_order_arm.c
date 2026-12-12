/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawTextToBackgroundLayer main_02016fe4_usa_operand_order
#define GetBackgroundMapAddress target_02009d54
#define DrawTextDefaultFont target_0208b098
#define NNS_G2dMapScrToCharText target_0208b14c
#define MemFill32 target_02095568
#define GetGraphicsTileBase target_02008ac0
#define GetBackgroundLayerIndex target_02009c9c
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


M2C_UNK DrawTextDefaultFont();
M2C_UNK NNS_G2dMapScrToCharText();
M2C_UNK MemFill32();
extern M2C_UNK target_021a0ad0;
extern s32 target_020c08e8;
extern s32 target_021a2b30;
s32 GetGraphicsTileBase();
s32 GetBackgroundLayerIndex();
s32 GetBackgroundMapAddress();

void DrawTextToBackgroundLayer(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 field;
    void *temp_r0;

    M2C_FIELD(arg0, s32 *, 0) = arg1;
    M2C_FIELD(arg0, s32 *, 4) = arg3;
    M2C_FIELD(((GetBackgroundLayerIndex(M2C_FIELD(arg0, s32 *, 0)) * 0x14) + (s32) &target_021a0ad0), s8 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x4C) = arg4;
    if (!(target_021a2b30 & 1)) {
        target_020c08e8 = arg5;
        target_021a2b30 |= 1;
    }
    DrawTextDefaultFont(((void *)arg0) + 8, GetGraphicsTileBase(M2C_FIELD(arg0, s32 *, 0)) + (arg2 << 5), 0x40, M2C_FIELD(arg0, s32 *, 0x4C), 4);
    MemFill32(0, GetBackgroundMapAddress(M2C_FIELD(arg0, s32 *, 0)), 0x1000);
    NNS_G2dMapScrToCharText(GetBackgroundMapAddress(M2C_FIELD(arg0, s32 *, 0)), 0x40, M2C_FIELD(arg0, s32 *, 0x4C), 0, target_020c08e8, 0x40, arg2, 0xD);
    field = (s32) M2C_FIELD(arg0, s32 *, 4);
    temp_r0 = ((void *)arg0) + 8;
    M2C_FIELD(arg0, void **, 0x20) = temp_r0;
    M2C_FIELD(arg0, s32 *, 0x24) = field;
    M2C_FIELD(arg0, s32 *, 0x28) = 2;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C), M2C_UNK (**)(void *, M2C_UNK), 4)(temp_r0, 1);
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0x100;
}
