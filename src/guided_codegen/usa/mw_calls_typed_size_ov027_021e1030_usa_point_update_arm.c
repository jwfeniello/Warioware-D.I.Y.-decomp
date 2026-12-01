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
M2C_UNK * target_020263a8(void);
M2C_UNK * target_020263b8(void);
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c975c;
extern M2C_UNK target_020c97d8;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e1454;
extern M2C_UNK target_021e145c;
extern M2C_UNK target_021e1464;
extern M2C_UNK target_021e2180;
extern M2C_UNK target_021e236c;
extern M2C_UNK target_021e24fc;
extern M2C_UNK target_021e255c;
extern M2C_UNK target_021e25cc;
extern M2C_UNK target_021e3468;
extern s32 target_021e2968;
extern s32 target_021e3368;
extern void *target_021cb850;
s32  target_0203465c_a3(s32, s32, s32);
s32  target_020b3f68_a3(s32, s32, s32);
s32  target_021e1174_a3(s32, s32, s32);
s32 target_02005b70(void *);
s32 target_020060e8(void *, s32);
s32 target_02012898(void *);
s32 target_0202645c(void);
s32 target_020346b8(s32, s32);
s32 target_0208e9f8(s32, s32, s32, s32, s32, s32);
u16  target_0208fa18_a8(s32, s32, s32, s32, s32, s32, s32, s32);
u16 *  target_020059b4_a2(void *, s32);
u16 * target_020059b4(void *);
u16 target_02034698(s32, s32);
u16 target_0208fa18(s32, s32);
void  target_0200274c_a1(s32);
void  target_02005ba4_a4(void *, s32, s32, s32);
void  target_02011960_a4(void *, s32, s32, s32);
void  target_020346e8_a3(void *, s32, s32);
void  target_0208c3f0_a3(void **, u16, s32);
void  target_021e0fd8_a3(s32, s32, s32);
void  target_021e1310_a2(void *, s32);
void *  target_0200feb4_a4(void *, s32, s32, s32);
void * target_02005b54(void *);
void * target_0200feb4(void *);
void * target_02011758(void *);
void * target_02011f90(void *);
void * target_020346c0(void *);
void * target_02035084(void *, void *);
void target_0200138c(void *);
void target_0200274c(void);
void target_02005ba4(void *, s32);
void target_020061c8(void *);
void target_0200aa2c(void *, s16);
void target_0200ea20(void *, s32);
void target_0200f084(void *, s16, s32, u16, u8);
void target_02011960(void *, s32, s32);
void target_02012198(void *, s32, s32, s32, u8);
void target_020346e8(void *, s32);
void target_02035ad4(void);
void target_02037bd4(void *, void *, u8, s32, s32);
void target_0208c368(void **, s8);
void target_0208c3b0(void **, s32, s32);
void target_0208c3d0(void **, s32, s8);
void target_0208c3f0(void **, u16);
void target_020b5f70(void *, s32, s32, void *, void *);
void target_021e04c4(void *, void *);
void target_021e0990(void *);
void target_021e1030(void *, s32);
void target_021e1204(void *);
void target_021e1280(void *);

void ov027_021e1030_usa_point_update(void *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    u8 outgoing_0;
    s16 temp_r4;
    s16 temp_r5;
    s32 temp_r1;

    temp_r5 = VOL_FIELD(&target_021e3368, s16 *, 0xC2);
    temp_r4 = VOL_FIELD(&target_021e3368, s16 *, 0xC4);
    outgoing_0 = 4;
    target_0200f084(arg0 + 0x2C48, (s16) (temp_r5 - 0x40), (s32) temp_r4, 0x20U, outgoing_0);
    outgoing_0 = 4;
    target_0200f084(arg0 + 0x2DB8, temp_r5, (s32) temp_r4, 0x20U, outgoing_0);
    target_02011960(arg0 + 0x2DB8, 0, arg1 * 2);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e2180, s32 *, 0x98);
        point.y = VOL_FIELD(&target_021e2180, s32 *, 0x9C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x2E6C)) = point;
    }
}
