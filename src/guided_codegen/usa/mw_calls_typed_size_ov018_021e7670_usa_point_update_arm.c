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
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020c975c;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a2b3c;
extern M2C_UNK target_02207820;
extern s32 target_020c0544;
extern s32 target_020c0588;
extern s32 target_020c0b60;
extern s32 target_021a2760;
extern s32 target_021a2bac;
extern s32 target_021a2c24;
extern s32 target_021a2c40;
extern s32 target_021a2c48;
extern s32 target_021a2c50;
s32 target_02047940(void *);
s32 target_020b3f68(s32, s32);
s32 target_020b6384(s32 *, M2C_UNK *, M2C_UNK *, s32);
s8 *  target_0200c3cc_a4(M2C_UNK *, s32, s32, s32);
s8 * target_0200c3cc(M2C_UNK *, s32);
void  target_0200d814_a2(void *, s32);
void  target_0200ea20_a4(void *, s32, s32, s32);
void  target_02011cc8_a3(void *, s16, s32);
void  target_020346e8_a4(void *, s32, s32, s32);
void  target_02037c78_a4(void *, void *, s32, s32);
void  target_02039d3c_a4(void *, s32, s32, s32);
void  target_021e01e4_a3(void *, s32, s32);
void  target_021ea214_a4(void *, s32, s32, s32);
void  target_021eb4fc_a4(void *, s32, s32, s32);
void * target_0201168c(void *, u32);
void * target_021e68f0(void *, void *);
void target_02005ba4(void *, s32);
void target_02005be0(void *, s32);
void target_0200620c(void *, s32, s32);
void target_0200906c(void *, s32, s32, u32, u32, void *, s32, s32);
void target_0200aa2c(void *, s16);
void target_0200d75c(s16, u8, s32, s32, s32, s32);
void target_0200d814(void *);
void target_0200ea20(void *, s32);
void target_0200f084(void *, s16, s32, u16, u8);
void target_02011960(void *, s32, s32);
void target_02012198(void *, s32, s32, s32, u8);
void target_020183a4(void *);
void target_020183dc(void *);
void target_020346e8(void *, s32);
void target_02037bd4(void *, void *, u8, s32, s32);
void target_02037cb4(void *, void *, s32);
void target_02037cf8(void *, void *, s32, s32);
void target_02038a28(void *, void *, s32, s32, s32, s32, s32, s32, s32, s32);
void target_0203956c(void *, s32, s32);
void target_02039814(void *, s32);
void target_02039864(void *);
void target_0208c240(s32, s32);
void target_021dee6c(void *, void *);
void target_021def24(void *);
void target_021e48b0(void *);
void target_021e6f48(void *, s32);
void target_021e7670(void *);
void target_021e973c(void *);
void target_021e9834(void *);
void target_021e9dac(void *);
void target_021e9fbc(void *);
void target_021ea40c(void *);
void target_021ea640(void *);
void target_021ea7ec(void *);
void target_021eac94(void *);
void target_021eadfc(void *);
void target_021eae58(void *, s32);
void target_021eaeac(void *, s32);
void target_021eaf3c(void *);
void target_021eb160(void *);
void target_021eb444(void *);
void target_021ebce4(void *, s32);
void target_021ebda8(void *);

void ov018_021e7670_usa_point_update(void *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    u8 outgoing_0;
    s32 temp_r1;
    s32 var_r5;

    target_02005be0(arg0 + 0x23484, 0);
    target_02005ba4(arg0 + 0x2347C, 0xAE);
    outgoing_0 = 1;
    target_02012198(arg0 + 0x22B34, 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_02207820, s32 *, 0x438);
        point.y = VOL_FIELD(&target_02207820, s32 *, 0x43C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x22BE8)) = point;
    }
    var_r5 = 0;
    do {
        target_0208c240(var_r5 + 0xB, 0x10);
        var_r5 += 1;
    } while (var_r5 < 4);
    target_0208c240(0xF, 0x10);
}
