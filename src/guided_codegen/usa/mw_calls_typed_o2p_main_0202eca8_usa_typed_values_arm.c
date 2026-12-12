/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountUsedEditorObjectSlots main_0202eca8_usa_typed_values
#define IsObjectSlotUsed target_02030964
#define IsObjectRuleSlotUsed target_02030a34
#define CountActiveMicrogameObjects target_020313b4
#define MemCopyAsm target_020956d8
#define IsValidArchiveHeader target_0202da58
#define CreateMicrogameObject target_0202ea98
#define AppendAnimationFrame target_0202eed8
#define GetObjectAnimationByte16 target_02031458
#define IsMicrogameObjectNameTaken target_0203187c
#define IsObjectAnimationNameTaken target_020318e8
#define Strlen_020ab40c target_020ab40c
#define GetMessageString target_0200c3cc
#define GetObjectTotalCapacity target_02031188
#define GetFreeObjectTileCount target_0203135c
#define WriteRuleBits target_0202d610
#define SetAnimationSlotByte target_0202e5d4
#define ClearMicrogameScriptData target_020302c0
#define InitBothTrackEntries target_020304f0
#define CopyNameWithCyclingSuffix target_02031964
#define CopyNameWithAlternateSuffix target_02031a70
#define MemFill32 target_02095568
#define MemFill32_0209561c target_0209561c
#define MemClear target_020b68d0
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

struct Data_GetMessageString_result {
    u8 padding_0[1];
    s8 field_1;
    s8 field_2;
};
struct Data_IsValidArchiveHeader_arg0 {
    u16 field_0;
    u16 field_2;
};
struct Data_func_0202e96c_arg0 {
    u16 field_0;
    u16 field_2;
    u8 padding_4[160];
    u8 field_a4;
    u8 padding_a5[59];
    u16 field_e0;
    u8 padding_e2[2];
    u32 field_e4;
    u8 padding_e8[12313];
    u8 field_3101;
    u8 padding_3102[34904];
    u8 field_b95a;
    u8 field_b95b;
    u8 field_b95c;
    u8 padding_b95d[3];
    u8 field_b960;
};
struct Data_CountUsedEditorObjectSlots_arg0 {
    u8 padding_0[58870];
    u8 field_e5f6;
};
struct Data_ClearMicrogameScriptData_arg0 {
    u8 padding_0[12545];
    u8 field_3101;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern s32 target_021a2760;
extern u16 target_020b7d00;
s32 IsValidArchiveHeader(struct Data_IsValidArchiveHeader_arg0 *);
s32 CreateMicrogameObject(u8 *, s32, s32);
s32 AppendAnimationFrame(void *, s32, s32);
s32 target_0202f5e8(u8 *, s32, s32, s32, s32, u8, s32, s32);
s32 IsObjectSlotUsed(s32, s32);
s32 IsObjectRuleSlotUsed(void *, s32, s32);
s32 CountActiveMicrogameObjects(s32);
s32 GetObjectAnimationByte16(s32, s32, s32);
s32 IsMicrogameObjectNameTaken(void *, u8 *, s32);
s32 IsObjectAnimationNameTaken(s32, u8 *, s32, s32);
s32 Strlen_020ab40c(u8 *);
struct Data_GetMessageString_result * GetMessageString(M2C_UNK *, s32);
u16 GetObjectTotalCapacity(M2C_UNK *, s32);
u16 GetFreeObjectTileCount(s32);
void WriteRuleBits(s32, s32, s32, s32);
void SetAnimationSlotByte(s32, s32, u8);
void ClearMicrogameScriptData(struct Data_ClearMicrogameScriptData_arg0 *);
void InitBothTrackEntries(s32);
void CopyNameWithCyclingSuffix(u8 *, u8 *, s32);
void CopyNameWithAlternateSuffix(u8 *, u8 *, s32, s32);
void MemFill32(s32, void *, u32);
void MemFill32_0209561c(u32, s32, u32);
void MemCopyAsm(u16 *, u32, u32);
void MemClear(u8 *, s32);

s32 CountUsedEditorObjectSlots(struct Data_CountUsedEditorObjectSlots_arg0 *arg0, s32 arg1, s32 arg2, u16 *arg3) {
    s32 var_r3;
    u8 *temp_r2;

    if ((arg1 < 0) || (arg1 >= 0xF)) {
        return 0;
    }
    if (IsObjectSlotUsed((s32) arg0, arg1) == 0) {
        return 0;
    }
    if ((arg2 == 0) && (IsObjectRuleSlotUsed(arg0, arg1, 0) == 0)) {
        var_r3 = CountActiveMicrogameObjects((s32) arg0) - 1;
        while (var_r3 >= 0) {
            temp_r2 = &arg0->padding_0[var_r3];
            M2C_FIELD((((void *)temp_r2) + 0xE5F6), s8 *, 1) = (s8) M2C_FIELD(temp_r2, s8 *, 0xE5F6);
            var_r3 -= 1;
        }
        arg0->field_e5f6 = (u8) arg1;
    }
    MemCopyAsm(arg3, (arg2 * 0x78) + ((arg1 * 0x2D0) + (s32) (&arg0->padding_0[0x89] + 0xBB00)), 0x78U);
    return 1;
}
