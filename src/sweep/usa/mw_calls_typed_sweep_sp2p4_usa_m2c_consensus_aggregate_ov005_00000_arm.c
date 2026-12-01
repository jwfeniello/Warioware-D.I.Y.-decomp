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
M2C_UNK ** target_02011b80(M2C_UNK **);
M2C_UNK ** target_0203d70c(M2C_UNK **);
M2C_UNK ** target_0204094c(M2C_UNK **);
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02206464;
extern M2C_UNK target_02206e84;
extern M2C_UNK target_02206ee4;
extern M2C_UNK target_02206f54;
s32 target_02005b70(void *);
s32 target_0200cd04(void *);
s32 target_02012898(void *);
s32 target_0203a420(void *);
s32 target_0203d6e4(void *);
void * target_01ff81fc(void *);
void * target_02008c44(void *);
void * target_0200c05c(void *);
void * target_0203553c(void *, void *);
void * target_021defa8(void *);
void * target_021defd8(void *);
void * target_021dfb78(void *);
void target_02002878(void *);
void target_020b6020(void *, s32, s32, void *);
void target_021e0900(void *);

void * ov005_021def48_usa_m2c_consensus_sweep_sp2p4_aggregate(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0) = 0;
    M2C_FIELD(arg0, s8 *, 1) = 0;
    M2C_FIELD(arg0, Copy2 *, 0x4) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    target_021defa8(arg0 + 0xC);
    target_021defd8(arg0 + 0x58);
    target_021defa8(arg0 + 0x98);
    target_021defd8(arg0 + 0xE4);
    M2C_FIELD(arg0, s8 *, 0x124) = 0;
    M2C_FIELD(arg0, s8 *, 0x125) = 0;
    return arg0;
}

void * ov005_021dfbe0_usa_m2c_consensus_sweep_sp2p4_this_all(void *arg0) {
    void **temp_r0;
    void *temp_r5;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_02206e84;
    M2C_FIELD(arg0, M2C_UNK **, 0x4BB9C) = &target_02206f54;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_02206ee4;
    target_021e0900(arg0);
    target_02005b70(arg0 + 0x4BB88);
    target_02005b70(arg0 + 0x4BB80);
    temp_r5 = M2C_FIELD(arg0, void **, 0x28E7C);
    if (temp_r5 != NULL) {
        target_021dfb78(temp_r5);
        target_02002878(temp_r5);
    }
    target_0200c05c(arg0 + 0x28CC8);
    target_01ff81fc(arg0 + 0x28C78);
    target_01ff81fc(arg0 + 0x28C28);
    target_01ff81fc(arg0 + 0x28BD8);
    target_01ff81fc(arg0 + 0x28B88);
    target_02008c44(arg0 + 0x28B74);
    target_02008c44(arg0 + 0x28B60);
    target_02008c44(arg0 + 0x28B4C);
    target_02008c44(arg0 + 0x28B38);
    target_02008c44(arg0 + 0x28B24);
    target_02008c44(arg0 + 0x28B10);
    target_02008c44(arg0 + 0x28AFC);
    target_02008c44(arg0 + 0x28AE8);
    target_02008c44(arg0 + 0x28AD4);
    target_020b6020(arg0 + 0x288CC, 0x1A, 0x14, target_02008c44);
    target_020b6020(arg0 + 0x2887C, 4, 0x14, target_02008c44);
    target_02005b70(arg0 + 0x28860);
    target_0200cd04(arg0 + 0x287C4);
    target_02005b70(arg0 + 0x28798);
    target_0200cd04(arg0 + 0x286FC);
    target_02005b70(arg0 + 0x286D0);
    target_0200cd04(arg0 + 0x28634);
    target_02005b70(arg0 + 0x28608);
    target_0200cd04(arg0 + 0x2856C);
    target_02005b70(arg0 + 0x28540);
    target_0200cd04(arg0 + 0x284A4);
    target_020b6020(arg0 + 0x27EC0, 4, 0x170, target_02012898);
    target_020b6020(arg0 + 0x27A70, 3, 0x170, target_02012898);
    target_0203a420(arg0 + 0x278E0);
    target_0203a420(arg0 + 0x27750);
    target_020b6020(arg0 + 0x26610, 0xC, 0x170, target_02012898);
    target_02011b80(arg0 + 0x26538);
    target_02012898(arg0 + 0x263C8);
    target_02012898(arg0 + 0x26258);
    target_020b6020(arg0 + 0x22E98, 0x24, 0x170, target_02012898);
    target_0204094c(arg0 + 0x22BDC);
    temp_r0 = M2C_FIELD(arg0, void ***, 0x22BD8);
    if (temp_r0 != NULL) {
        M2C_FIELD(*temp_r0, M2C_UNK (**)(), 4)(temp_r0);
    }
    target_0203d70c(arg0 + 0x191F4);
    target_02012898(arg0 + 0x19084);
    target_020b6020(arg0 + 0x18C34, 3, 0x170, target_02012898);
    target_020b6020(arg0 + 0x187E4, 3, 0x170, target_02012898);
    target_02011b80(arg0 + 0x1870C);
    target_02011b80(arg0 + 0x18634);
    target_02012898(arg0 + 0x184C4);
    target_02012898(arg0 + 0x18354);
    target_02011b80(arg0 + 0x1827C);
    target_02012898(arg0 + 0x1810C);
    target_020b6020(arg0 + 0x1758C, 8, 0x170, target_02012898);
    target_02011b80(arg0 + 0x174B4);
    target_020b6020(arg0 + 0x16934, 8, 0x170, target_02012898);
    target_020b6020(arg0 + 0x15DB4, 8, 0x170, target_02012898);
    target_020b6020(arg0 + 0x15214, 8, 0x174, target_0203d6e4);
    target_020b6020(arg0 + 0x14694, 8, 0x170, target_02012898);
    target_02011b80(arg0 + 0x145BC);
    target_02011b80(arg0 + 0x144E4);
    target_020b6020(arg0 + 0x13F24, 4, 0x170, target_02012898);
    target_02011b80(arg0 + 0x13E4C);
    target_020b6020(arg0 + 0x11BCC, 0x18, 0x170, target_02012898);
    target_02011b80(arg0 + 0x11AF4);
    target_020b6020(arg0 + 0x11254, 6, 0x170, target_02012898);
    target_020b6020(arg0 + 0x1099C, 6, 0x174, target_0203d6e4);
    target_020b6020(arg0 + 0x1054C, 3, 0x170, target_02012898);
    target_02011b80(arg0 + 0x10474);
    target_020b6020(arg0 + 0x10194, 2, 0x170, target_02012898);
    target_02011b80(arg0 + 0x100BC);
    target_020b6020(arg0 + 0xF25C, 0xA, 0x170, target_02012898);
    target_020b6020(arg0 + 0xE3FC, 0xA, 0x170, target_02012898);
    target_02011b80(arg0 + 0xE324);
    target_020b6020(arg0 + 0xB804, 0x1E, 0x170, target_02012898);
    target_020b6020(arg0 + 0xA9A4, 0xA, 0x170, target_02012898);
    target_020b6020(arg0 + 0xA274, 5, 0x170, target_02012898);
    target_020b6020(arg0 + 0x9B44, 5, 0x170, target_02012898);
    target_02011b80(arg0 + 0x9A6C);
    target_020b6020(arg0 + 0x94AC, 4, 0x170, target_02012898);
    target_02011b80(arg0 + 0x93D4);
    target_020b6020(arg0 + 0x6E74, 0x1A, 0x170, target_02012898);
    target_02011b80(arg0 + 0x6D9C);
    target_02011b80(arg0 + 0x6CC4);
    target_02011b80(arg0 + 0x6BEC);
    target_020b6020(arg0 + 0x4ADC, 0x17, 0x170, target_02012898);
    target_02011b80(arg0 + 0x4A04);
    target_020b6020(arg0 + 0x45B4, 3, 0x170, target_02012898);
    target_02011b80(arg0 + 0x44DC);
    target_020b6020(arg0 + 0x408C, 3, 0x170, target_02012898);
    target_020b6020(arg0 + 0x3ACC, 4, 0x170, target_02012898);
    target_020b6020(arg0 + 0x37EC, 2, 0x170, target_02012898);
    target_02011b80(arg0 + 0x3714);
    target_020b6020(arg0 + 0x32C4, 3, 0x170, target_02012898);
    target_02011b80(arg0 + 0x31EC);
    target_020b6020(arg0 + 0x27DC, 7, 0x170, target_02012898);
    target_02011b80(arg0 + 0x2704);
    target_02011b80(arg0 + 0x262C);
    target_0203553c(arg0, &target_02206464);
    return arg0;
}

void * ov005_021e026c_usa_m2c_consensus_sweep_sp2p4_this_all(void *arg0) {
    void **temp_r0;
    void *temp_r5;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_02206e84;
    M2C_FIELD(arg0, M2C_UNK **, 0x4BB9C) = &target_02206f54;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_02206ee4;
    target_021e0900(arg0);
    target_02005b70(arg0 + 0x4BB88);
    target_02005b70(arg0 + 0x4BB80);
    temp_r5 = M2C_FIELD(arg0, void **, 0x28E7C);
    if (temp_r5 != NULL) {
        target_021dfb78(temp_r5);
        target_02002878(temp_r5);
    }
    target_0200c05c(arg0 + 0x28CC8);
    target_01ff81fc(arg0 + 0x28C78);
    target_01ff81fc(arg0 + 0x28C28);
    target_01ff81fc(arg0 + 0x28BD8);
    target_01ff81fc(arg0 + 0x28B88);
    target_02008c44(arg0 + 0x28B74);
    target_02008c44(arg0 + 0x28B60);
    target_02008c44(arg0 + 0x28B4C);
    target_02008c44(arg0 + 0x28B38);
    target_02008c44(arg0 + 0x28B24);
    target_02008c44(arg0 + 0x28B10);
    target_02008c44(arg0 + 0x28AFC);
    target_02008c44(arg0 + 0x28AE8);
    target_02008c44(arg0 + 0x28AD4);
    target_020b6020(arg0 + 0x288CC, 0x1A, 0x14, target_02008c44);
    target_020b6020(arg0 + 0x2887C, 4, 0x14, target_02008c44);
    target_02005b70(arg0 + 0x28860);
    target_0200cd04(arg0 + 0x287C4);
    target_02005b70(arg0 + 0x28798);
    target_0200cd04(arg0 + 0x286FC);
    target_02005b70(arg0 + 0x286D0);
    target_0200cd04(arg0 + 0x28634);
    target_02005b70(arg0 + 0x28608);
    target_0200cd04(arg0 + 0x2856C);
    target_02005b70(arg0 + 0x28540);
    target_0200cd04(arg0 + 0x284A4);
    target_020b6020(arg0 + 0x27EC0, 4, 0x170, target_02012898);
    target_020b6020(arg0 + 0x27A70, 3, 0x170, target_02012898);
    target_0203a420(arg0 + 0x278E0);
    target_0203a420(arg0 + 0x27750);
    target_020b6020(arg0 + 0x26610, 0xC, 0x170, target_02012898);
    target_02011b80(arg0 + 0x26538);
    target_02012898(arg0 + 0x263C8);
    target_02012898(arg0 + 0x26258);
    target_020b6020(arg0 + 0x22E98, 0x24, 0x170, target_02012898);
    target_0204094c(arg0 + 0x22BDC);
    temp_r0 = M2C_FIELD(arg0, void ***, 0x22BD8);
    if (temp_r0 != NULL) {
        M2C_FIELD(*temp_r0, M2C_UNK (**)(), 4)(temp_r0);
    }
    target_0203d70c(arg0 + 0x191F4);
    target_02012898(arg0 + 0x19084);
    target_020b6020(arg0 + 0x18C34, 3, 0x170, target_02012898);
    target_020b6020(arg0 + 0x187E4, 3, 0x170, target_02012898);
    target_02011b80(arg0 + 0x1870C);
    target_02011b80(arg0 + 0x18634);
    target_02012898(arg0 + 0x184C4);
    target_02012898(arg0 + 0x18354);
    target_02011b80(arg0 + 0x1827C);
    target_02012898(arg0 + 0x1810C);
    target_020b6020(arg0 + 0x1758C, 8, 0x170, target_02012898);
    target_02011b80(arg0 + 0x174B4);
    target_020b6020(arg0 + 0x16934, 8, 0x170, target_02012898);
    target_020b6020(arg0 + 0x15DB4, 8, 0x170, target_02012898);
    target_020b6020(arg0 + 0x15214, 8, 0x174, target_0203d6e4);
    target_020b6020(arg0 + 0x14694, 8, 0x170, target_02012898);
    target_02011b80(arg0 + 0x145BC);
    target_02011b80(arg0 + 0x144E4);
    target_020b6020(arg0 + 0x13F24, 4, 0x170, target_02012898);
    target_02011b80(arg0 + 0x13E4C);
    target_020b6020(arg0 + 0x11BCC, 0x18, 0x170, target_02012898);
    target_02011b80(arg0 + 0x11AF4);
    target_020b6020(arg0 + 0x11254, 6, 0x170, target_02012898);
    target_020b6020(arg0 + 0x1099C, 6, 0x174, target_0203d6e4);
    target_020b6020(arg0 + 0x1054C, 3, 0x170, target_02012898);
    target_02011b80(arg0 + 0x10474);
    target_020b6020(arg0 + 0x10194, 2, 0x170, target_02012898);
    target_02011b80(arg0 + 0x100BC);
    target_020b6020(arg0 + 0xF25C, 0xA, 0x170, target_02012898);
    target_020b6020(arg0 + 0xE3FC, 0xA, 0x170, target_02012898);
    target_02011b80(arg0 + 0xE324);
    target_020b6020(arg0 + 0xB804, 0x1E, 0x170, target_02012898);
    target_020b6020(arg0 + 0xA9A4, 0xA, 0x170, target_02012898);
    target_020b6020(arg0 + 0xA274, 5, 0x170, target_02012898);
    target_020b6020(arg0 + 0x9B44, 5, 0x170, target_02012898);
    target_02011b80(arg0 + 0x9A6C);
    target_020b6020(arg0 + 0x94AC, 4, 0x170, target_02012898);
    target_02011b80(arg0 + 0x93D4);
    target_020b6020(arg0 + 0x6E74, 0x1A, 0x170, target_02012898);
    target_02011b80(arg0 + 0x6D9C);
    target_02011b80(arg0 + 0x6CC4);
    target_02011b80(arg0 + 0x6BEC);
    target_020b6020(arg0 + 0x4ADC, 0x17, 0x170, target_02012898);
    target_02011b80(arg0 + 0x4A04);
    target_020b6020(arg0 + 0x45B4, 3, 0x170, target_02012898);
    target_02011b80(arg0 + 0x44DC);
    target_020b6020(arg0 + 0x408C, 3, 0x170, target_02012898);
    target_020b6020(arg0 + 0x3ACC, 4, 0x170, target_02012898);
    target_020b6020(arg0 + 0x37EC, 2, 0x170, target_02012898);
    target_02011b80(arg0 + 0x3714);
    target_020b6020(arg0 + 0x32C4, 3, 0x170, target_02012898);
    target_02011b80(arg0 + 0x31EC);
    target_020b6020(arg0 + 0x27DC, 7, 0x170, target_02012898);
    target_02011b80(arg0 + 0x2704);
    target_02011b80(arg0 + 0x262C);
    target_0203553c(arg0, &target_02206464);
    target_02002878(arg0);
    return arg0;
}

