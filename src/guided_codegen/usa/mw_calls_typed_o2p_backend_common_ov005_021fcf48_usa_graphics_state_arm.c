/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferSlotAvailability ov005_021fcf48_usa_graphics_state
#define SetTransferSlotEnabled target_0220185c
#define IsValidArchiveHeader target_0202da58
#define ClearSaveRecordIfEnabled target_0202878c
#define IsEntryFlagSet target_020400d8
#define IsTransferReceiveModeActive target_021ea9f4
#define IsTransferSendModeActive target_021fa288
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

struct Data_ClearSaveRecordIfEnabled_arg0 {
    u8 padding_0[80];
    u32 field_50;
    u16 field_54;
};
struct Data_ClearSaveRecordIfEnabled_arg1 {
    u8 padding_0[165];
    u8 field_a5;
    u8 field_a6;
    u8 padding_a7[57];
    u16 field_e0;
    u8 padding_e2[2];
    u32 field_e4;
};
struct Data_IsValidArchiveHeader_arg0 {
    u16 field_0;
    u16 field_2;
};
struct Data_func_ov005_021ea9f4_arg0 {
    u8 padding_0[9700];
    u32 field_25e4;
    u8 padding_25e8[4];
    u32 field_25ec;
    u8 padding_25f0[5];
    u8 field_25f5;
};
struct Data_func_ov005_021fa288_arg0 {
    u8 padding_0[9700];
    u32 field_25e4;
    u8 padding_25e8[4];
    u32 field_25ec;
    u8 padding_25f0[4];
    u8 field_25f4;
};
struct Data_func_ov005_021fcf48_arg0 {
    u8 padding_0[9643];
    u8 field_25ab;
    u8 field_25ac;
    u8 padding_25ad[49];
    u8 field_25de;
    u8 padding_25df[5];
    u32 field_25e4;
    u8 padding_25e8[132508];
    s32 field_22b84;
    u8 padding_22b88[76];
    u32 field_22bd4;
};
extern struct Data_IsValidArchiveHeader_arg0 target_021a5d24;
s32 ClearSaveRecordIfEnabled(struct Data_ClearSaveRecordIfEnabled_arg0 *, struct Data_ClearSaveRecordIfEnabled_arg1 *, s32);
s32 IsValidArchiveHeader(struct Data_IsValidArchiveHeader_arg0 *);
s32 IsEntryFlagSet(s32, s32);
s32 IsTransferReceiveModeActive(struct Data_func_ov005_021ea9f4_arg0 *);
s32 IsTransferSendModeActive(struct Data_func_ov005_021fa288_arg0 *);
void SetTransferSlotEnabled(void *, s32, s32, s32);

void UpdateTransferSlotAvailability(struct Data_func_ov005_021fcf48_arg0 *arg0, s32 arg1, s32 arg2) {
    s32 var_r1;
    s32 var_r4_2;
    s32 var_r4;
    s32 var_r2;
    u8 temp_r0;
    s32 var_r5;
    s32 var_r6;
    s32 var_r2_2;
    void *data; s32 temp_r1;

    temp_r1 = arg0->field_22b84;
    var_r5 = 0;
    if ((temp_r1 >= 0) && (IsEntryFlagSet((s32) (&arg0->padding_0[0x1F4] + 0x19000), temp_r1) != 0)) {
        var_r5 = 1;
    }
    var_r4 = 0;
    if (((s32) arg0->field_22b84 >= 0) && (IsValidArchiveHeader(&target_021a5d24) == 0)) {
        var_r4 = 1;
    }
    if ((u32) arg0->field_25e4 <= 1U) {
        temp_r0 = arg0->field_25ab;
        if (temp_r0 != 0) {
            var_r1 = 3;
        } else {
            var_r1 = 4;
        }
        if (temp_r0 == 0) {
            var_r6 = 3;
        } else {
            var_r6 = 4;
        }
        if (((s32) arg0->field_22b84 >= 0) && (var_r4 == 0)) {
            var_r2 = 1;
        } else {
            var_r2 = 0;
        }
        if (var_r5 != 0) {
            var_r2 = 0;
        }
        if (arg0->field_25ac != 0) {
            var_r2 = 0;
        }
        if (arg0->field_25de == 0) {
            var_r2 = 0;
        }
        SetTransferSlotEnabled(arg0, var_r1, var_r2, arg1);
        SetTransferSlotEnabled(arg0, var_r6, 0, 1);
        return;
    }
    if (IsTransferSendModeActive((struct Data_func_ov005_021fa288_arg0 *) arg0) != 0) {
        if ((var_r5 == 0) && (var_r4 == 0)) {
            var_r2_2 = 1;
        } else {
            var_r2_2 = 0;
        }
        SetTransferSlotEnabled(arg0, 2, var_r2_2, arg1);
        return;
    }
    if (IsTransferReceiveModeActive((struct Data_func_ov005_021ea9f4_arg0 *) arg0) == 0) {
        return;
    }
    if (arg0->field_25ac != 0) {
        return;
    }
    if (arg2 == 0) {
        return;
    }
    var_r4_2 = 0;
    if ((s32)arg0->field_22b84 >= 0) { data=&target_021a5d24; if (IsValidArchiveHeader(data)!=0) {
        var_r4_2 = ClearSaveRecordIfEnabled((struct Data_ClearSaveRecordIfEnabled_arg0 *) arg0->field_22bd4, (struct Data_ClearSaveRecordIfEnabled_arg1 *) data, 0);
    }
    }
    SetTransferSlotEnabled(arg0, 0x12, var_r4_2, arg1);
}
