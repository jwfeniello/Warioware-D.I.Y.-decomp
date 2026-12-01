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


extern M2C_UNK target_021e5bd4;
extern M2C_UNK target_021e5e98;
extern M2C_UNK target_021e5ef8;
extern M2C_UNK target_021e5f68;
s32 target_02012898(void *);
void * target_02005b54(void *);
void * target_02008c44(void *);
void * target_0200feb4(void *);
void * target_02011758(void *);
void * target_02011f90(void *);
void * target_02035084(void *, void *);
void * target_021de4e0(void *);
void target_0200138c(void *);
void target_02001c34(void *);
void target_02008c18(void *);
void target_020b5f70(void *, s32, s32, void *, void *);

void * ov011_021de508_usa_recovered_types(void *arg0) {
    void *temp_r1;
    void *temp_r0;
    s32 var_r3;
    s32 var_ip;

    target_0200138c(((void *)arg0) + 0x150D0);
    target_02035084(arg0, &target_021e5bd4);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e5e98;
    M2C_FIELD(arg0, M2C_UNK **, 0x150D0) = &target_021e5f68;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e5ef8;
    target_020b5f70(((void *)arg0) + 0x24E4, 3, 0x14, target_02008c18, target_02008c44);
    target_020b5f70(((void *)arg0) + 0x2520, 3, 0x14, target_02008c18, target_02008c44);
    target_0200feb4(((void *)arg0) + 0x255C);
    target_020b5f70(((void *)arg0) + 0x2634, 1, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x27A4);
    target_020b5f70(((void *)arg0) + 0x287C, 0x12, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x425C);
    target_020b5f70(((void *)arg0) + 0x4334, 0x50, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0xB634);
    target_020b5f70(((void *)arg0) + 0xB70C, 0x18, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0xD98C);
    target_020b5f70(((void *)arg0) + 0xDA64, 0x30, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x11F64);
    target_020b5f70(((void *)arg0) + 0x1203C, 3, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x1248C);
    target_020b5f70(((void *)arg0) + 0x12564, 0xB, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x13534);
    target_020b5f70(((void *)arg0) + 0x1360C, 8, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x1418C);
    target_020b5f70(((void *)arg0) + 0x14264, 3, 0x170, target_02011758, target_02012898);
    target_02011f90(((void *)arg0) + 0x146B4);
    target_021de4e0(((void *)arg0) + 0x14790);
    target_021de4e0(((void *)arg0) + 0x1486C);
    target_02001c34(((void *)arg0) + 0x1494C);
    target_02005b54(((void *)arg0) + 0x150C0);
    target_02005b54(((void *)arg0) + 0x150C8);
    var_r3 = 0;
    M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D4) = 0;
    M2C_FIELD(arg0, s32 *, 0x14B64) = 0;
    M2C_FIELD(arg0, s32 *, 0x14964) = 0;
    M2C_FIELD(arg0, s32 *, 0x14968) = 0;
    M2C_FIELD(arg0, s32 *, 0x14B84) = 0;
    M2C_FIELD(arg0, s32 *, 0x14B88) = 0;
    M2C_FIELD(arg0, s8 *, 0x14B8C) = 1;
    M2C_FIELD(arg0, s32 *, 0x14B90) = 0;
    M2C_FIELD(arg0, s32 *, 0x14BF4) = 0;
    M2C_FIELD(arg0, s32 *, 0x14BF8) = -1;
    M2C_FIELD(arg0, s32 *, 0x14BFC) = -1;
    M2C_FIELD(arg0, s32 *, 0x24D8) = 0;
    var_ip = 0;
    do {
        temp_r0 = arg0 + (var_r3 * 0x10);
        M2C_FIELD(temp_r0, s8 *, 0x14B94) = var_ip;
        M2C_FIELD(temp_r0, s32 *, 0x14B98) = var_ip;
        M2C_FIELD(temp_r0, s32 *, 0x14B9C) = var_ip;
        var_r3 += 1;
        M2C_FIELD(temp_r0, s32 *, 0x14BA0) = var_ip;
    } while (var_r3 < 6);
    var_ip = 0;
    do {
        temp_r1 = (var_ip * 0x18) + (s32) ((void *)arg0) + 0x14000;
        var_ip += 1;
        M2C_FIELD(temp_r1, s8 *, 0xC00) = 0;
    } while (var_ip < 0x20);
    M2C_FIELD(arg0, s8 *, 0x150BC) = 0;
    M2C_FIELD(arg0, s8 *, 0x150BD) = 0;
    M2C_FIELD(arg0, s32 *, 0x14F00) = 0;
    M2C_FIELD(arg0, s32 *, 0x15088) = 0;
    M2C_FIELD(arg0, s32 *, 0x15090) = 0;
    M2C_FIELD(arg0, s32 *, 0x15094) = 0;
    M2C_FIELD(arg0, s32 *, 0x15098) = 0;
    M2C_FIELD(arg0, s32 *, 0x150A8) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0x1509C) = 0;
    M2C_FIELD(arg0, s32 *, 0x150A0) = 0;
    M2C_FIELD(arg0, s32 *, 0x150A4) = 0;
    M2C_FIELD(arg0, s8 *, 0x150AC) = 0;
    M2C_FIELD(arg0, s8 *, 0x150AD) = 0;
    M2C_FIELD(arg0, s32 *, 0x150B0) = 0;
    return arg0;
}
