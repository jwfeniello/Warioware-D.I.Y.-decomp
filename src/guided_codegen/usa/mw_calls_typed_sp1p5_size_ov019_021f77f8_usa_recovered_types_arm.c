/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_0220f170;
extern s32 target_0200136c();
extern s32 target_02008c18();
extern s32 target_02008c44();
extern s32 target_02008e20();
extern s32 target_0200906c();
extern s32 target_02009380();
extern s32 target_02009770();
extern s32 target_0200c3cc();
extern s32 target_020169b0();
extern s32 target_0203099c();
extern s32 target_02031018();
extern s32 target_020376c4();
extern s32 target_021a2760;
extern s32 target_021cb850;
extern s32 target_021f86e0();
extern s32 target_021f879c();
extern s32 target_0220f198;
extern s32 target_0220f370;
extern s32 target_0220f37c;
extern s32 target_0220f424;
extern s32 target_0220f434;

void ov019_021f77f8_usa_recovered_types(void *arg0, u8 arg1) {
    s32 outgoing_c;
    s32 outgoing_8;
    void *outgoing_4;
    u32 outgoing_0;
    struct { void *methods; void *data; u16 dimensions[4]; u8 flags; } sp10;
    s32 temp_r0;

    target_0200136c((s32) &target_0220f170);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x2B744);
    switch (temp_r0) {
    case 0:
        if (arg1 != 0) {
            target_02009380(&target_021a0ad0, &target_0220f198, 0, 0);
        } else {
            target_02009380(&target_021a0ad0, &target_0220f370, 0, 0);
        }
        target_02008e20(&target_021a0b0c, 0U);
        outgoing_0 = 1;
        outgoing_4 = 0;
        outgoing_8 = 0;
        target_020169b0(arg0 + 0x2B978, 0, 0, 1, (u8) outgoing_0, (s32) outgoing_4, outgoing_8);
        M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 2;
        M2C_FIELD(&target_020c94f4, s32 *, 0x70) = 3;
        return;
    case 1:
        if (arg1 != 0) {
            target_02009380(&target_021a0ad0, &target_0220f198, 0, 0);
        } else {
            target_02009380(&target_021a0ad0, &target_0220f370, 0, 0);
        }
        target_02008c18((u32) &sp10);
        target_02009380(&sp10, &target_0220f37c, 0, 0);
        outgoing_0 = 0x10;
        outgoing_4 = &sp10;
        outgoing_8 = 4;
        outgoing_c = 4;
        target_0200906c(&target_021a0ad0, 4, 4, 0x18U, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
        target_02008e20(&target_021a0b0c, 0U);
        target_02008c44(&sp10);
        return;
    }
}
