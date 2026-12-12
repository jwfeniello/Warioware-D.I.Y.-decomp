/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTilemapCellPalette main_0200952c_usa_m2c_context_sweep_sp2p4_natural
#define GetTilemapCellAddress target_020099ec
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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern s32 GetTilemapCellAddress();

void SetTilemapCellPalette(void *arg0, u32 arg1, s32 arg2, s32 arg3) {
    s32 var_r1;
    u16 *temp_r0;

    temp_r0 = GetTilemapCellAddress(arg0, arg1, arg2);
    if (M2C_FIELD(arg0, u16 *, 0xE) == 1) {
        var_r1 = 1;
    } else {
        var_r1 = 2;
    }
    switch (var_r1) {
    case 1:
        return;
    case 2:
        *temp_r0 = (*temp_r0 & ~0xF000) | ((arg3 << 0xC) & 0xF000);
        return;
    }
}

