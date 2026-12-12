/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSpriteFrameEntryData main_0200ab08_usa_related_routine
#define NNS_G2dMakeCellToOams target_02089b5c
#define GetSpriteFrameEntry target_020883f8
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
s32 NNS_G2dMakeCellToOams(s32 *, s32, s32, s32 *, s32 *, s32, u32);
void * GetSpriteFrameEntry(void *, u32);

u32 GetSpriteFrameEntryData(void *arg0) {
    struct {
        s32 spC;
        u32 attributes; u8 pad_14[1016];
    } frame;
    u32 outgoing_8;
    s32 outgoing_4;
    s32 *outgoing_0;

    void *var_r2;

    if (M2C_FIELD(arg0, s32 *, 0x1C) != 0) {
        var_r2 = M2C_FIELD(arg0, void **, 0x50);
    } else {
        var_r2 = GetSpriteFrameEntry(M2C_FIELD(arg0, void **, 0x18), (u32) M2C_FIELD(arg0, u16 *, 0));
    }
    outgoing_0 = arg0 + 4;
    outgoing_4 = 0;
    outgoing_8 = 1;
    if (NNS_G2dMakeCellToOams(&frame.spC, 0x80, (s32) var_r2, NULL, outgoing_0, outgoing_4, outgoing_8) == 0) {
        return 0U;
    }
    return ((frame.attributes << 16) >> 28) + ((((u32) M2C_FIELD(arg0, u16 *, 0x9C)) << 16) >> 28);
}
