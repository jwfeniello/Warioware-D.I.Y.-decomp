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
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
M2C_UNK * target_02026484_a1000(void);
extern M2C_UNK target_02204ec8_a1010;
extern M2C_UNK target_02204ed4_a1011;
extern M2C_UNK target_02204eec_a1013;
extern M2C_UNK target_02206320_a1014;
extern M2C_UNK target_02205fa0;
extern s32 target_021a3880_a1003;
extern s32 target_021a38d0_a1005;
extern s32 target_02204ee0_a1012;
extern u8 target_02204e9c_a1008;
extern u8 target_02204eac_a1009;
extern void *target_021a3890_a1004;
s32 target_020268e0_a1001(s32, M2C_UNK *, void *, s32, u8 *);
s32 target_020268f8_a1002(s32, M2C_UNK *, s32, void *, s32);
s32 target_0202686c(s32, void *, s32, s32, u8 *);
void * target_021ee3ac_a1006(void *, s32, s32);
void * target_02203c6c_a1007(void *, void **, s32 *);



void ov005_021f006c_eur_family(void *arg0) {
    s32 sp4;
    s32 *temp_r4;
    void *temp_r0;
    void *temp_r5;

    target_02026484_a1000();
    temp_r5 = target_021ee3ac_a1006(arg0, target_021a3880_a1003, target_021a38d0_a1005);
    temp_r4 = target_02026484_a1000();
    M2C_FIELD(target_021a3890_a1004, M2C_UNK **, 0x8C0) = &target_02204ec8_a1010;
    M2C_FIELD(target_021a3890_a1004, s32 *, 0x8C4) = 6;
    M2C_FIELD(target_021a3890_a1004, s32 *, 0x8C8) = 1;
    M2C_FIELD(target_021a3890_a1004, u8 **, 0x8D0) = &target_02204e9c_a1008;
    M2C_FIELD(target_021a3890_a1004, s32 *, 0x8D4) = 2;
    M2C_FIELD(target_021a3890_a1004, s32 *, 0x8D8) = (s32) target_021a3880_a1003;
    M2C_FIELD(target_021a3890_a1004, u8 **, 0x8E0) = &target_02204eac_a1009;
    M2C_FIELD(target_021a3890_a1004, s32 *, 0x8E4) = 2;
    M2C_FIELD(target_021a3890_a1004, s32 *, 0x8E8) = (s32) target_021a38d0_a1005;
    M2C_FIELD(target_021a3890_a1004, M2C_UNK **, 0x8F0) = &target_02204eec_a1013;
    M2C_FIELD(target_021a3890_a1004, s32 *, 0x8F4) = 2;
    M2C_FIELD(target_021a3890_a1004, s32 *, 0x8F8) = (s32) M2C_FIELD(temp_r5, s32 *, 0x10);
    sp4 = 0;
    temp_r0 = target_02203c6c_a1007(arg0, (void **) target_021a3880_a1003, &sp4);
    M2C_FIELD(target_021a3890_a1004, M2C_UNK **, 0x900) = &target_02204ed4_a1011;
    M2C_FIELD(target_021a3890_a1004, s32 *, 0x904) = 8;
    M2C_FIELD(target_021a3890_a1004, void **, 0x908) = temp_r0;
    M2C_FIELD(target_021a3890_a1004, s32 *, 0x90C) = 0x100;
    if (M2C_FIELD(temp_r5, u8 *, 0) != 0) {
        target_020268f8_a1002((s32) temp_r4, &target_02204ee0_a1012, M2C_FIELD(temp_r5, s32 *, 4), target_021a3890_a1004 + 0x8C0, 5);
    } else {
        target_020268e0_a1001((s32) temp_r4, &target_02204ee0_a1012, target_021a3890_a1004 + 0x8C0, 5, temp_r5 + 4);
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02206320_a1014, const Copy2 *, 0x820);
}
