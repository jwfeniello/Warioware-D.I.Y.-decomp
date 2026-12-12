/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetObjectAnimationByte main_02031070_usa_m2c
#define GetFreeObjectTileCount main_0203135c_usa_m2c
#define GetMicrogameObjectSlotOrder main_02031618_usa_m2c
#define SetObjectOrder main_020315fc_usa_m2c
#define GetMicrogameCellPtr main_02031590_usa_m2c
#define IsObjectSlotUsed target_02030964
#define SetAnimationSlotByte target_0202e5d4
#define FindEndOfObjectTiles target_020312bc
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


 SetAnimationSlotByte();
extern s32 FindEndOfObjectTiles();
s32 IsObjectSlotUsed();

void SetObjectAnimationByte(s32 arg0, s32 arg1, M2C_UNK arg2, M2C_UNK arg3) {
    if (arg1 < 0) {
        return;
    }
    if (arg1 >= 0xF) {
        return;
    }
    SetAnimationSlotByte((arg1 * 0x88) + (arg0 + 0xB104), arg2, arg3);
}

u16 GetFreeObjectTileCount(void) {
    u32 temp_r0;

    temp_r0 = (u32) FindEndOfObjectTiles();
    if (temp_r0 >= 0x100U) {
        return 0U;
    }
    return (u16) (0x100 - temp_r0);
}

s8 GetMicrogameObjectSlotOrder(s32 arg0, s32 arg1) {
    s32 var_r1;
    s8 var_r4;

    if ((arg1 < 0) || (arg1 >= 0xF)) {
        return -1;
    }
    var_r4 = M2C_FIELD((arg0 + arg1), s8 *, 0xE5F6);
    var_r1 = 0;
    if (((s32) var_r4 >= 0) && ((s32) var_r4 < 0xF)) {
        var_r1 = 1;
    }
    if (var_r1 == 0) {
        return -1;
    }
    if (IsObjectSlotUsed(arg0, (s32) var_r4) == 0) {
        var_r4 = -1;
    }
    return var_r4;
}

void SetObjectOrder(s32 arg0, s32 arg1, s8 arg2) {
    if (arg1 < 0) {
        return;
    }
    if (arg1 < 0xF) {
        M2C_FIELD((arg0 + arg1), s8 *, 0xE5F6) = arg2;
    }
}

s32 GetMicrogameCellPtr(s32 arg0, s32 arg1, s32 arg2) {
    if (IsObjectSlotUsed() == 0) {
        return 0;
    }
    if ((arg2 >= 0) && (arg2 < 6)) {
        return (arg2 * 0x78) + ((arg1 * 0x2D0) + (arg0 + 0xBB89));
    }
    return 0;
}

