/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadExceptionActionEntry main_020b66c8_usa_recovered_locals
#define DecodeUnsignedNumber target_020b4a08
#define DecodeSignedNumber target_020b497c
#define FindExceptionRecord target_020b4af8
#define ExecuteUnwindActions target_020b4fa4
#define FindMostRecentException target_020b5854
#define IsInSpecification target_020b59a8
#define ThrowCatchCompare target_020b64bc
#define GetExceptionActionType target_020b4c00
#define NextAction target_020b4c1c
#define FindExceptionHandler target_020b5b38
#define HandleUnexpected target_020b5ad8
#define SetupExceptionCatchInfo target_020b5d14
#define ThrowHandler target_020b5d70
#define DynamicCastSearch target_020b6154
#define CallTerminate target_020b646c
#define RestoreExceptionContextAndJump target_020b67b8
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

struct Data_FindExceptionRecord_arg1 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
};
struct Data_GetExceptionActionType_arg0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_NextAction_arg0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_ExecuteUnwindActions_arg1 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_FindMostRecentException_arg1 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u32 field_14;
};
struct Data_FindMostRecentException_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
};
struct Data_IsInSpecification_arg1 {
    u32 field_0;
    u8 padding_4[8];
    u32 field_c;
};
struct Data_HandleUnexpected_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u8 padding_c[12];
    u32 field_18;
};
struct Data_HandleUnexpected_arg2 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
};
struct Data_FindExceptionHandler_arg1 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u32 field_14;
};
struct Data_FindExceptionHandler_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
};
struct Data_SetupExceptionCatchInfo_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u8 padding_c[12];
    u32 field_18;
};
struct Data_ThrowHandler_arg0 {
    u8 padding_0[16];
    u32 field_10;
};
struct Data_func_020b666c_arg0 {
    u8 padding_0[24];
    u32 field_18;
    u8 padding_1c[68];
    u32 field_60;
    u8 padding_64[4];
    u16 field_68;
    u8 field_6a;
};
struct Data_ReadExceptionActionEntry_arg1 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_ReadExceptionActionEntry_arg0 {
    u8 padding_0[104];
    u16 field_68;
    u8 field_6a;
    u8 field_6b;
    u8 field_6c;
};
struct Data_RestoreExceptionContextAndJump_arg0 {
    u8 padding_0[44];
    u32 field_2c;
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u32 field_3c;
    u32 field_40;
    u32 field_44;
    u32 field_48;
    u8 padding_4c[16];
    u32 field_5c;
    u8 padding_60[4];
    u32 field_64;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
s32 DecodeSignedNumber(s8 *, s32 *);
s32 FindExceptionRecord(s32, struct Data_FindExceptionRecord_arg1 *);
s32 ExecuteUnwindActions(u8 **, struct Data_ExecuteUnwindActions_arg1 *, void *);
s32 FindMostRecentException(struct Data_FindMostRecentException_arg0 *, struct Data_FindMostRecentException_arg1 *);
s32 IsInSpecification(u8 *, struct Data_IsInSpecification_arg1 *);
s32 ThrowCatchCompare(u8 *, u8 *, u32 *);
u32 GetExceptionActionType(struct Data_GetExceptionActionType_arg0 *);
u32 NextAction(struct Data_NextAction_arg0 *);
void * DecodeUnsignedNumber(u8 *, s32 *);
void * FindExceptionHandler(struct Data_FindExceptionHandler_arg0 *, struct Data_FindExceptionHandler_arg1 *, s32 *);
void HandleUnexpected(struct Data_HandleUnexpected_arg0 *, u32 *, struct Data_HandleUnexpected_arg2 *, void *);
void SetupExceptionCatchInfo(struct Data_SetupExceptionCatchInfo_arg0 *, s32, s32);
void ThrowHandler(struct Data_ThrowHandler_arg0 *);
void DynamicCastSearch(s32 *, void *, u32 *);
void CallTerminate(void);
void target_020b66c8(struct Data_ReadExceptionActionEntry_arg0 *, struct Data_ReadExceptionActionEntry_arg1 *);
void RestoreExceptionContextAndJump(struct Data_RestoreExceptionContextAndJump_arg0 *, void *);

void ReadExceptionActionEntry(struct Data_ReadExceptionActionEntry_arg0 *arg0, struct Data_ReadExceptionActionEntry_arg1 *arg1) {
    u32 temp_r1;
    u8 var_r2;
    u8 var_r0;
    s32 temp_r4;
    u8 var_r2_2;
    u8 temp_r0;
    u8 *temp_r0_2;
    s32 temp_r5;

    temp_r1 = arg1->field_4;
    temp_r0 = VOL_FIELD(temp_r1, u8 *, 0);
    temp_r4 = temp_r0 & 0x40;
    if (temp_r4 != 0) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    arg0->field_6b = var_r2;
    if (temp_r0 & 0x20) {
        var_r2_2 = 1;
    } else {
        var_r2_2 = 0;
    }
    temp_r5 = temp_r0 & 0x80;
    arg0->field_6a = var_r2_2;
    if (temp_r5 != 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    arg0->field_6c = var_r0;
    arg0->field_68 = VOL_FIELD(temp_r1, u8 *, 1) * 0x10;
    arg0->field_68 |= 0x4000;
    temp_r0_2 = DecodeUnsignedNumber(temp_r1 + 2, (s32 *) &arg0->padding_0[0x60]);
    if (temp_r4 != 0) {
        DecodeUnsignedNumber(temp_r0_2, (s32 *) &arg0->padding_0[0x64]);
    }
    if (temp_r4 != 0) {
        if (temp_r5 != 0) {
            VOL_FIELD(arg0, s32 *, 0x18) = (s32) VOL_FIELD(arg0, s32 *, 0x38);
        } else {
            VOL_FIELD(arg0, s32 *, 0x18) = (s32) VOL_FIELD(arg0, s32 *, 0x48);
        }
        return;
    }
    VOL_FIELD(arg0, s32 *, 0x18) = (s32) VOL_FIELD(arg0, s32 *, 0x14);
}
