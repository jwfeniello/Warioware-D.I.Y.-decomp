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
M2C_UNK ** target_0200dc94(void);
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020c975c;
extern M2C_UNK target_020c97d8;
extern M2C_UNK target_021cc990;
extern M2C_UNK target_021cc998;
extern s32 target_020c0544;
extern s32 target_020c2244;
extern s32 target_020c27c8;
extern s32 target_020c2840;
extern s32 target_020c28ac;
extern s32 target_020c28b8;
s16 target_0204c84c(void **, s16 *, u32 *);
s32 target_01ff863c(void *, M2C_UNK *, s32, s32);
s32 target_02034e88(void *);
s32 target_02047940(void *);
s32 target_0204c618(void);
s32 target_0204ce94(void **, s32 *, u32 *);
s32 target_020b6384(s32 *, M2C_UNK *, M2C_UNK *, s32);
u32 target_0200fef8(void);
u32 target_0208f6f8(s32);
u8 target_020059d8(void *);
u8 target_020059e0(void *);
u8 target_0204700c(void *, u32);
u8 target_0204c52c(void **, u8 *, u32 *);
u8 target_0204c6d4(void **, u8 *, u32 *);
void target_01ff8364(void *);
void target_0200136c(M2C_UNK *);
void target_0200274c(void);
void target_0200aa2c(void *, s16);
void target_0200ea20(void *, s32);
void target_02010eb0(void *, void *);
void target_020118bc(void *, s32, s32, s32);
void target_02012198(void *, s32, s32, s32, u8);
void target_02034ec0(void *);
void target_02044cb0(void *, s16, s16);
void target_020463c0(void *, s8, s16, s16);
void target_0204645c(void *);
void target_02046700(void *, s32, s32, u32, u16);
void target_0204674c(void *, s32, s32, s32, u16);
void target_02046814(s32 *, s32, s32);
void target_02046830(void *, s32, s32);
void target_02046a2c(void *);
void target_0204cfe0(void *);
void target_021ea640(void *);
void target_021ebde8(void *, s32);

u8 main_02047a08_usa_recovered_operand(void *arg0) {
    u8 sp1;
    u8 sp0;
    s32 var_r1;
    s32 var_r4;
    s32 var_r5;
    s32 var_r6;
    s32 var_r7;
    void *temp_r1;

    if (M2C_FIELD(arg0, void **, 0x11C) == NULL) {
        return 1U;
    }
    u8 *table = (u8 *)&target_021cc998; sp1 = 0;
    sp0 = 0;
    target_0204c52c((void **) arg0, &sp1, table + 4);
    target_0204c6d4((void **) arg0, &sp0, table + 0xC);
    var_r1 = 0;
    var_r4 = 0;
    var_r5 = 0;
    var_r6 = 0;
    var_r7 = 0;
    switch (sp0) {
    default:
        break;
    case 0:
        var_r1 = 1;
        var_r4 = 1;
        var_r5 = 1;
        var_r6 = 1;
        var_r7 = 1;
        break;
    case 1:
        var_r1 = 1;
        break;
    case 2:
        var_r4 = 1;
        var_r5 = 1;
        break;
    case 3:
        var_r5 = 1;
        break;
    case 4:
        var_r6 = 1;
        break;
    case 5:
        var_r7 = 1;
        break;
    }
    if (var_r1 != 0) {
        target_0200ea20(M2C_FIELD(arg0, void **, 0x11C) + 0x7A8, (s32) sp1);
    }
    if (var_r4 != 0) {
        target_0200ea20(M2C_FIELD(arg0, void **, 0x11C) + 0x918, (s32) sp1);
    }
    if (var_r7 != 0) {
        target_0200ea20(M2C_FIELD(arg0, void **, 0x11C) + 0x638, (s32) sp1);
    }
    if (var_r5 != 0) {
        target_0200ea20(M2C_FIELD(arg0, void **, 0x11C) + 0xA88, (s32) sp1);
    }
    if ((var_r6 != 0) && (sp1 != 0) && (temp_r1 = M2C_FIELD(arg0, void **, 0x120), (temp_r1 != NULL))) {
        target_02044cb0(M2C_FIELD(arg0, void **, 0x11C), (s16) ((s16) (M2C_FIELD(temp_r1, s16 *, 0x14) + M2C_FIELD(temp_r1, s16 *, 0x38)) + 0x10), (s16) ((s16) (M2C_FIELD(temp_r1, s16 *, 0x16) + M2C_FIELD(temp_r1, s16 *, 0x3A)) - 0x10));
    }
    return 1U;
}
