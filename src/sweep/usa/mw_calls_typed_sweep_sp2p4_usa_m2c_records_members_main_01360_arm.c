/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define VerifySaveRecordChecksum main_0202d2dc_usa_m2c_records_members_sweep_sp2p4_natural
#define strncmp target_020ab684
#define ByteChecksum target_0202d3e8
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

struct Data_VerifySaveRecordChecksum_arg0 {
    u8 padding_0[166684];
    u32 field_28b1c;
};
struct Data_VerifySaveRecordChecksum_arg1 {
    u32 field_0;
    u8 padding_4[12];
    u32 field_10;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern s32 target_020b7c80;
s32 strncmp(s8 *, M2C_UNK *, s32);
u32 ByteChecksum(u8 *, u32);

s32 VerifySaveRecordChecksum(struct Data_VerifySaveRecordChecksum_arg0 *arg0, struct Data_VerifySaveRecordChecksum_arg1 *arg1) {
    u32 temp_r1;
    u32 temp_r2;
    u32 temp_r5;

    if (strncmp((s8 *) &arg1->padding_4[4], &target_020b7c80, 8) != 0) {
        return 0;
    }
    temp_r5 = arg1->field_10;
    arg1->field_10 = 0;
    if (temp_r5 != ByteChecksum((u8 *) arg1, 0x3000U)) {
        return 0;
    }
    arg1->field_10 = temp_r5;
    temp_r2 = arg1->field_0;
    if (temp_r2 > (u32) arg0->field_28b1c) {
        arg0->field_28b1c = temp_r2;
    }
    temp_r1 = arg1->field_0;
    if (temp_r1 < 0xEU) {
        return 0;
    }
    arg0->field_28b1c = temp_r1;
    return 1;
}

