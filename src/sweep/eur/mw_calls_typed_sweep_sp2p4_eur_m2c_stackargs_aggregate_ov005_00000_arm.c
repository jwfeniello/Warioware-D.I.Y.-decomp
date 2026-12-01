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
M2C_UNK ** target_02011c5c(M2C_UNK **);
M2C_UNK ** target_0203e2f0(M2C_UNK **);
M2C_UNK ** target_02041530(M2C_UNK **);
extern M2C_UNK target_022077e4;
extern M2C_UNK target_02208240;
extern M2C_UNK target_022082a0;
extern M2C_UNK target_02208310;
s32 target_02005c10(void *);
s32 target_0200cde0(void *);
s32 target_02012974(void *);
s32 target_0203af44(void *);
void * target_01ff81fc(void *);
void * target_02008ce4(void *);
void * target_0200c0fc(void *);
void * target_0203606c(void *, void *);
void * target_0203e2c8(void *);
void * target_021e0888(void *);
void target_02002918(void *);
void target_020b6c44(void *, s32, s32, void *);
void target_021e1640(void *);

void * ov005_021e08f0_eur_m2c_stackargs_sweep_sp2p4_this_all(void *arg0) {
    void **temp_r0;
    void *temp_r5;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_02208240;
    M2C_FIELD(arg0, M2C_UNK **, 0x4C71C) = &target_02208310;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_022082a0;
    target_021e1640(arg0);
    target_02005c10(arg0 + 0x4C708);
    target_02005c10(arg0 + 0x4C700);
    temp_r5 = M2C_FIELD(arg0, void **, 0x299FC);
    if (temp_r5 != NULL) {
        target_021e0888(temp_r5);
        target_02002918(temp_r5);
    }
    target_0200c0fc(arg0 + 0x29848);
    target_01ff81fc(arg0 + 0x297F8);
    target_01ff81fc(arg0 + 0x297A8);
    target_01ff81fc(arg0 + 0x29758);
    target_01ff81fc(arg0 + 0x29708);
    target_02008ce4(arg0 + 0x296F4);
    target_02008ce4(arg0 + 0x296E0);
    target_02008ce4(arg0 + 0x296CC);
    target_02008ce4(arg0 + 0x296B8);
    target_02008ce4(arg0 + 0x296A4);
    target_02008ce4(arg0 + 0x29690);
    target_02008ce4(arg0 + 0x2967C);
    target_02008ce4(arg0 + 0x29668);
    target_02008ce4(arg0 + 0x29654);
    target_020b6c44(arg0 + 0x2944C, 0x1A, 0x14, target_02008ce4);
    target_020b6c44(arg0 + 0x293FC, 4, 0x14, target_02008ce4);
    target_02005c10(arg0 + 0x293E0);
    target_0200cde0(arg0 + 0x29344);
    target_02005c10(arg0 + 0x29318);
    target_0200cde0(arg0 + 0x2927C);
    target_02005c10(arg0 + 0x29250);
    target_0200cde0(arg0 + 0x291B4);
    target_02005c10(arg0 + 0x29188);
    target_0200cde0(arg0 + 0x290EC);
    target_02005c10(arg0 + 0x290C0);
    target_0200cde0(arg0 + 0x29024);
    target_020b6c44(arg0 + 0x28A40, 4, 0x170, target_02012974);
    target_020b6c44(arg0 + 0x285F0, 3, 0x170, target_02012974);
    target_0203af44(arg0 + 0x28460);
    target_0203af44(arg0 + 0x282D0);
    target_020b6c44(arg0 + 0x27190, 0xC, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x270B8);
    target_02012974(arg0 + 0x26F48);
    target_02012974(arg0 + 0x26DD8);
    target_020b6c44(arg0 + 0x23A18, 0x24, 0x170, target_02012974);
    target_02041530(arg0 + 0x2375C);
    temp_r0 = M2C_FIELD(arg0, void ***, 0x23758);
    if (temp_r0 != NULL) {
        M2C_FIELD(*temp_r0, M2C_UNK (**)(), 4)(temp_r0);
    }
    target_0203e2f0(arg0 + 0x19D74);
    target_02012974(arg0 + 0x19C04);
    target_020b6c44(arg0 + 0x197B4, 3, 0x170, target_02012974);
    target_020b6c44(arg0 + 0x19364, 3, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x1928C);
    target_02011c5c(arg0 + 0x191B4);
    target_02012974(arg0 + 0x19044);
    target_02012974(arg0 + 0x18ED4);
    target_02011c5c(arg0 + 0x18DFC);
    target_02012974(arg0 + 0x18C8C);
    target_020b6c44(arg0 + 0x1810C, 8, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x18034);
    target_020b6c44(arg0 + 0x174B4, 8, 0x170, target_02012974);
    target_020b6c44(arg0 + 0x16934, 8, 0x170, target_02012974);
    target_020b6c44(arg0 + 0x15DB4, 8, 0x170, target_02012974);
    target_020b6c44(arg0 + 0x15214, 8, 0x174, target_0203e2c8);
    target_020b6c44(arg0 + 0x14694, 8, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x145BC);
    target_02011c5c(arg0 + 0x144E4);
    target_020b6c44(arg0 + 0x13F24, 4, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x13E4C);
    target_020b6c44(arg0 + 0x11BCC, 0x18, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x11AF4);
    target_020b6c44(arg0 + 0x11254, 6, 0x170, target_02012974);
    target_020b6c44(arg0 + 0x1099C, 6, 0x174, target_0203e2c8);
    target_020b6c44(arg0 + 0x1054C, 3, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x10474);
    target_020b6c44(arg0 + 0x10194, 2, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x100BC);
    target_020b6c44(arg0 + 0xF25C, 0xA, 0x170, target_02012974);
    target_020b6c44(arg0 + 0xE3FC, 0xA, 0x170, target_02012974);
    target_02011c5c(arg0 + 0xE324);
    target_020b6c44(arg0 + 0xB804, 0x1E, 0x170, target_02012974);
    target_020b6c44(arg0 + 0xA9A4, 0xA, 0x170, target_02012974);
    target_020b6c44(arg0 + 0xA274, 5, 0x170, target_02012974);
    target_020b6c44(arg0 + 0x9B44, 5, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x9A6C);
    target_020b6c44(arg0 + 0x94AC, 4, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x93D4);
    target_020b6c44(arg0 + 0x6E74, 0x1A, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x6D9C);
    target_02011c5c(arg0 + 0x6CC4);
    target_02011c5c(arg0 + 0x6BEC);
    target_020b6c44(arg0 + 0x4ADC, 0x17, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x4A04);
    target_020b6c44(arg0 + 0x45B4, 3, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x44DC);
    target_020b6c44(arg0 + 0x408C, 3, 0x170, target_02012974);
    target_020b6c44(arg0 + 0x3ACC, 4, 0x170, target_02012974);
    target_020b6c44(arg0 + 0x37EC, 2, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x3714);
    target_020b6c44(arg0 + 0x32C4, 3, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x31EC);
    target_020b6c44(arg0 + 0x27DC, 7, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x2704);
    target_02011c5c(arg0 + 0x262C);
    target_0203606c(arg0, &target_022077e4);
    return arg0;
}

void * ov005_021e0f94_eur_m2c_stackargs_sweep_sp2p4_this_all(void *arg0) {
    void **temp_r0;
    void *temp_r5;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_02208240;
    M2C_FIELD(arg0, M2C_UNK **, 0x4C71C) = &target_02208310;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_022082a0;
    target_021e1640(arg0);
    target_02005c10(arg0 + 0x4C708);
    target_02005c10(arg0 + 0x4C700);
    temp_r5 = M2C_FIELD(arg0, void **, 0x299FC);
    if (temp_r5 != NULL) {
        target_021e0888(temp_r5);
        target_02002918(temp_r5);
    }
    target_0200c0fc(arg0 + 0x29848);
    target_01ff81fc(arg0 + 0x297F8);
    target_01ff81fc(arg0 + 0x297A8);
    target_01ff81fc(arg0 + 0x29758);
    target_01ff81fc(arg0 + 0x29708);
    target_02008ce4(arg0 + 0x296F4);
    target_02008ce4(arg0 + 0x296E0);
    target_02008ce4(arg0 + 0x296CC);
    target_02008ce4(arg0 + 0x296B8);
    target_02008ce4(arg0 + 0x296A4);
    target_02008ce4(arg0 + 0x29690);
    target_02008ce4(arg0 + 0x2967C);
    target_02008ce4(arg0 + 0x29668);
    target_02008ce4(arg0 + 0x29654);
    target_020b6c44(arg0 + 0x2944C, 0x1A, 0x14, target_02008ce4);
    target_020b6c44(arg0 + 0x293FC, 4, 0x14, target_02008ce4);
    target_02005c10(arg0 + 0x293E0);
    target_0200cde0(arg0 + 0x29344);
    target_02005c10(arg0 + 0x29318);
    target_0200cde0(arg0 + 0x2927C);
    target_02005c10(arg0 + 0x29250);
    target_0200cde0(arg0 + 0x291B4);
    target_02005c10(arg0 + 0x29188);
    target_0200cde0(arg0 + 0x290EC);
    target_02005c10(arg0 + 0x290C0);
    target_0200cde0(arg0 + 0x29024);
    target_020b6c44(arg0 + 0x28A40, 4, 0x170, target_02012974);
    target_020b6c44(arg0 + 0x285F0, 3, 0x170, target_02012974);
    target_0203af44(arg0 + 0x28460);
    target_0203af44(arg0 + 0x282D0);
    target_020b6c44(arg0 + 0x27190, 0xC, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x270B8);
    target_02012974(arg0 + 0x26F48);
    target_02012974(arg0 + 0x26DD8);
    target_020b6c44(arg0 + 0x23A18, 0x24, 0x170, target_02012974);
    target_02041530(arg0 + 0x2375C);
    temp_r0 = M2C_FIELD(arg0, void ***, 0x23758);
    if (temp_r0 != NULL) {
        M2C_FIELD(*temp_r0, M2C_UNK (**)(), 4)(temp_r0);
    }
    target_0203e2f0(arg0 + 0x19D74);
    target_02012974(arg0 + 0x19C04);
    target_020b6c44(arg0 + 0x197B4, 3, 0x170, target_02012974);
    target_020b6c44(arg0 + 0x19364, 3, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x1928C);
    target_02011c5c(arg0 + 0x191B4);
    target_02012974(arg0 + 0x19044);
    target_02012974(arg0 + 0x18ED4);
    target_02011c5c(arg0 + 0x18DFC);
    target_02012974(arg0 + 0x18C8C);
    target_020b6c44(arg0 + 0x1810C, 8, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x18034);
    target_020b6c44(arg0 + 0x174B4, 8, 0x170, target_02012974);
    target_020b6c44(arg0 + 0x16934, 8, 0x170, target_02012974);
    target_020b6c44(arg0 + 0x15DB4, 8, 0x170, target_02012974);
    target_020b6c44(arg0 + 0x15214, 8, 0x174, target_0203e2c8);
    target_020b6c44(arg0 + 0x14694, 8, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x145BC);
    target_02011c5c(arg0 + 0x144E4);
    target_020b6c44(arg0 + 0x13F24, 4, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x13E4C);
    target_020b6c44(arg0 + 0x11BCC, 0x18, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x11AF4);
    target_020b6c44(arg0 + 0x11254, 6, 0x170, target_02012974);
    target_020b6c44(arg0 + 0x1099C, 6, 0x174, target_0203e2c8);
    target_020b6c44(arg0 + 0x1054C, 3, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x10474);
    target_020b6c44(arg0 + 0x10194, 2, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x100BC);
    target_020b6c44(arg0 + 0xF25C, 0xA, 0x170, target_02012974);
    target_020b6c44(arg0 + 0xE3FC, 0xA, 0x170, target_02012974);
    target_02011c5c(arg0 + 0xE324);
    target_020b6c44(arg0 + 0xB804, 0x1E, 0x170, target_02012974);
    target_020b6c44(arg0 + 0xA9A4, 0xA, 0x170, target_02012974);
    target_020b6c44(arg0 + 0xA274, 5, 0x170, target_02012974);
    target_020b6c44(arg0 + 0x9B44, 5, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x9A6C);
    target_020b6c44(arg0 + 0x94AC, 4, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x93D4);
    target_020b6c44(arg0 + 0x6E74, 0x1A, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x6D9C);
    target_02011c5c(arg0 + 0x6CC4);
    target_02011c5c(arg0 + 0x6BEC);
    target_020b6c44(arg0 + 0x4ADC, 0x17, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x4A04);
    target_020b6c44(arg0 + 0x45B4, 3, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x44DC);
    target_020b6c44(arg0 + 0x408C, 3, 0x170, target_02012974);
    target_020b6c44(arg0 + 0x3ACC, 4, 0x170, target_02012974);
    target_020b6c44(arg0 + 0x37EC, 2, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x3714);
    target_020b6c44(arg0 + 0x32C4, 3, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x31EC);
    target_020b6c44(arg0 + 0x27DC, 7, 0x170, target_02012974);
    target_02011c5c(arg0 + 0x2704);
    target_02011c5c(arg0 + 0x262C);
    target_0203606c(arg0, &target_022077e4);
    target_02002918(arg0);
    return arg0;
}

