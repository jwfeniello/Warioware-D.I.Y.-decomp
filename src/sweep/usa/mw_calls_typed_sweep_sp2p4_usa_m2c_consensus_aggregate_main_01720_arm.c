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
extern M2C_UNK target_020bfc00;
extern s32 target_020c1b7c;
s32 target_02012898(void *);
void * target_01ff81fc(void *);
void * target_02005b54(void *);
void * target_0200fe84(void);
void * target_02011758(void *);
void target_01ff81c4(void *);
void target_0200ea20(void *, s32);
void target_0203ca04(void *);
void target_020b5f70(void *, s32, s32, void *, void *);

void * main_0203a888_usa_m2c_consensus_sweep_sp2p4_aggregate(void *arg0) {
    target_0200fe84();
    M2C_FIELD(arg0, s32 **, 0) = &target_020c1b7c;
    target_01ff81c4(arg0 + 0xE8);
    target_01ff81c4(arg0 + 0x110);
    target_020b5f70(arg0 + 0x138, 0x24, 0x28, target_01ff81c4, target_01ff81fc);
    target_02005b54(arg0 + 0x6D8);
    target_020b5f70(arg0 + 0x6E0, 0x41, 0x170, target_02011758, target_02012898);
    target_020b5f70(arg0 + 0x6450, 3, 0x170, target_02011758, target_02012898);
    target_020b5f70(arg0 + 0x68A0, 0xA, 0x170, target_02011758, target_02012898);
    target_02011758(arg0 + 0x7700);
    target_020b5f70(arg0 + 0x7870, 0x24, 0x170, target_02011758, target_02012898);
    target_02011758(arg0 + 0xAC30);
    target_02011758(arg0 + 0xADA0);
    target_02011758(arg0 + 0xAF10);
    target_02011758(arg0 + 0xB080);
    target_02011758(arg0 + 0xB1F0);
    target_02011758(arg0 + 0xB360);
    M2C_FIELD(arg0, s32 *, 0xD8) = 0;
    M2C_FIELD(arg0, s32 *, 0xDC) = 0;
    M2C_FIELD(arg0, s32 *, 0xE0) = 0;
    M2C_FIELD(arg0, s32 *, 0xE4) = 0;
    M2C_FIELD(arg0, s32 *, 0xB4D0) = 0;
    M2C_FIELD(arg0, s32 *, 0xB4D4) = 0;
    M2C_FIELD(arg0, s32 *, 0xB4D8) = 0;
    M2C_FIELD(arg0, s32 *, 0xB4DC) = 0;
    M2C_FIELD(arg0, s8 *, 0xB624) = 0;
    M2C_FIELD(arg0, s8 *, 0xB625) = 0;
    M2C_FIELD(arg0, s8 *, 0xB626) = 0;
    target_0200ea20(arg0 + 0xAF10, 0);
    M2C_FIELD(arg0, s16 *, 0xB628) = 0;
    M2C_FIELD(arg0, s16 *, 0xB62A) = 2;
    M2C_FIELD(arg0, s8 *, 0xB62C) = 0;
    target_0203ca04(arg0);
    M2C_FIELD(arg0, Copy2 *, 0xb630) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg0, Copy2 *, 0xb638) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg0, Copy2 *, 0xb640) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg0, s32 *, 0xB648) = 0;
    return arg0;
}

