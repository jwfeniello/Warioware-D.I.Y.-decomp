/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearAllObjectRules main_0203064c_usa_m2c
#define HasObjectAnimationFrames main_0203099c_usa_m2c
#define CopyRecordBlockBB89 main_0202fec0_usa_m2c
#define IsMicrogameObjectInUse main_02030d0c_usa_m2c
#define ClearObjectRuleEntry main_02030784_usa_m2c
#define ProcessMicrogameSubobject main_02030d4c_usa_m2c
#define RemoveRuleActionChecked main_020306b0_usa_m2c
#define IsSceneRecordSlotFree main_02030b08_usa_m2c
#define IsEditorRuleSet main_02030ad8_usa_m2c
#define IsObjectSlotUsed main_02030964_usa_m2c
#define CopyRecordBlockB95A main_0202fe9c_usa_m2c
#define CopyRecordBlockE5B9 main_0202fee4_usa_m2c
#define MemCopy32 target_020955c4
#define IsMicrogameObjectReferenced target_0202df5c
#define RemoveRuleAction target_0202dd00
#define ShiftRecordRuleEntries target_0202dee0
#define ClearObjectRule target_02030520
#define ReadRuleBits target_0202d690
#define ReadMicrogameRuleBits target_02030d60
#define GetObjectAnimationByte16 target_02031458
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


 RemoveRuleAction();
 ShiftRecordRuleEntries();
 IsMicrogameObjectReferenced();
 ClearObjectRule();
 MemCopy32();
s32 ReadRuleBits();
s32 target_02030964();
s32 ReadMicrogameRuleBits();
s32 GetObjectAnimationByte16();

void ClearAllObjectRules(void *arg0, s32 arg1) {
    s32 var_r4;

    if (arg1 < 0) {
        return;
    }
    if (arg1 >= 0xF) {
        return;
    }
    var_r4 = 0;
    do {
        ClearObjectRule(arg0, arg1, var_r4);
        var_r4 += 1;
    } while (var_r4 < 6);
}

s32 HasObjectAnimationFrames(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_r0;

    if (target_02030964() == 0) {
        return 0;
    }
    if ((arg2 >= 0) && (arg2 < 4)) {
        if (GetObjectAnimationByte16(arg0, arg1, arg2) >= 1) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        return var_r0;
    }
    return 0;
}

void CopyRecordBlockBB89(s32 arg0, s32 arg1) {
    MemCopy32(arg1 + 0xBB89, arg0 + 0xBB89, 0x2EE0U);
}

s32 IsMicrogameObjectInUse(s32 arg0, M2C_UNK arg1) {
    s32 var_r4;

    var_r4 = 1;
    if ((IsMicrogameObjectReferenced(arg0 + 0xBB89) == 0) && (ReadMicrogameRuleBits(arg0, arg1) == 0)) {
        var_r4 = 0;
    }
    return var_r4;
}

void ClearObjectRuleEntry(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 < 0) {
        return;
    }
    if (arg1 >= 6) {
        return;
    }
    if (arg2 < 0) {
        return;
    }
    if (arg2 >= 6) {
        return;
    }
    ShiftRecordRuleEntries((arg1 * 6) + (arg0 + 0xE5B9), arg2);
}

void ProcessMicrogameSubobject(s32 arg0) {
    IsMicrogameObjectReferenced(arg0 + 0xBB89);
}

void RemoveRuleActionChecked(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg1 < 0) {
        return;
    }
    if (arg1 >= 0xF) {
        return;
    }
    if (arg2 < 0) {
        return;
    }
    if (arg2 >= 6) {
        return;
    }
    if (arg3 < 0) {
        return;
    }
    if (arg3 >= 6) {
        return;
    }
    RemoveRuleAction((arg2 * 0x78) + ((arg1 * 0x2D0) + (arg0 + 0xBB89)), arg3);
}

s32 IsSceneRecordSlotFree(s32 arg0, s32 arg1) {
    s32 var_r0;

    if ((arg1 >= 0) && (arg1 < 5)) {
        if (M2C_FIELD((arg0 + arg1), u8 *, 0xF680) == 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        return var_r0;
    }
    return 0;
}

s32 IsEditorRuleSet(s32 arg0, s32 arg1) {
    if (ReadRuleBits((void *) ((arg1 * 6) + (arg0 + 0xE5B9)), 0, 4) != 0) {
        return 1;
    }
    return 0;
}

s32 IsObjectSlotUsed(s32 arg0, s32 arg1) {
    s32 var_r0;

    if ((arg1 >= 0) && (arg1 < 0xF)) {
        if (M2C_FIELD(((arg1 * 0x88) + arg0), u8 *, 0xB105) != 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        return var_r0;
    }
    return 0;
}

void CopyRecordBlockB95A(s32 arg0, s32 arg1) {
    MemCopy32(arg1 + 0xB95A, arg0 + 0xB95A, 0x22FU);
}

void CopyRecordBlockE5B9(s32 arg0, s32 arg1) {
    MemCopy32(arg1 + 0xE5B9, arg0 + 0xE5B9, 0x24U);
}

