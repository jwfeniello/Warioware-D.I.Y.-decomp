/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsObjectRuleBitsTwo main_0202e54c_usa_m2c
#define SetAnimationSlotByte main_0202e5d4_usa_m2c
#define ClearScriptSceneData main_0202e7e4_usa_m2c
#define IsRuleValueTwo main_0202e58c_usa_m2c
#define IsRuleValueNonZero main_0202e504_usa_m2c
#define IsObjectRuleBitsNonZero main_0202e4c4_usa_m2c
#define ReadRuleBits target_0202d690
#define ClampUnsigned_0202dcec target_0202dcec
#define MemFill32 target_02095568
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 MemFill32();
u32 ReadRuleBits();
u32 ClampUnsigned_0202dcec();

s32 IsObjectRuleBitsTwo(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (ClampUnsigned_0202dcec(ReadRuleBits((arg2 * 0x78) + ((arg1 * 0x2D0) + arg0) + (arg3 * 8), 0x34, 2), 0U, 2U) == 2) {
        return 1;
    }
    return 0;
}

void SetAnimationSlotByte(s32 arg0, s32 arg1, u8 arg2) {
    if (arg1 < 0) {
        return;
    }
    if (arg1 < 4) {
        M2C_FIELD(((arg1 * 0x1C) + arg0), u8 *, 0x15) = arg2;
    }
}

void ClearScriptSceneData(s32 arg0) {
    MemFill32(0, arg0 + 0xBB89, 0x2EE0);
}

s32 IsRuleValueTwo(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (ClampUnsigned_0202dcec(ReadRuleBits((arg3 * 0xC) + ((arg2 * 0x78) + ((arg1 * 0x2D0) + arg0) + 0x30), 0x44, 2), 0U, 2U) == 2) {
        return 1;
    }
    return 0;
}

s32 IsRuleValueNonZero(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (ClampUnsigned_0202dcec(ReadRuleBits((arg3 * 0xC) + ((arg2 * 0x78) + ((arg1 * 0x2D0) + arg0) + 0x30), 0x44, 2), 0U, 2U) != 0) {
        return 1;
    }
    return 0;
}

s32 IsObjectRuleBitsNonZero(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (ClampUnsigned_0202dcec(ReadRuleBits((arg2 * 0x78) + ((arg1 * 0x2D0) + arg0) + (arg3 * 8), 0x34, 2), 0U, 2U) != 0) {
        return 1;
    }
    return 0;
}

