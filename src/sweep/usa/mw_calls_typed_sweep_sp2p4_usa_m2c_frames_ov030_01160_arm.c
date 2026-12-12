/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Copy32 target_02095540
#define AccessPointCreate target_0220c300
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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
M2C_UNK Copy32();
M2C_UNK target_0220c7c4();
M2C_UNK target_0222de88();
M2C_UNK target_02244b80();
extern M2C_UNK target_0223a6ec;
extern M2C_UNK target_0224ee24;
extern s8 target_0225577c;
s32 AccessPointCreate();
void * target_0223c5d8();

void ov030_0223a49c_usa_m2c_sweep_sp2p4_frame_10(void) {
    struct {
        s32 sp0;
        M2C_UNK sp4;
        u8 pad_8[6];
        s8 spE;
        u8 pad_f[1];
    } frame;



    s32 temp_r0;
    void *temp_r4;

    temp_r4 = target_0223c5d8();
    Copy32(&target_0224ee24, &frame.sp4, 0xC);
    target_0222de88(0, &frame.sp0);
    if (frame.sp0 == 2) {
        frame.spE = 4;
    } else {
        frame.spE = M2C_FIELD(temp_r4, u8 *, 0xF4) + 1;
    }
    temp_r0 = AccessPointCreate(&frame.sp4);
    M2C_FIELD(&target_0225577c, s32 *, 4) = temp_r0;
    if ((temp_r0 != 0) && (frame.sp0 == 0)) {
        target_0220c7c4(M2C_FIELD(temp_r4, u8 *, 0xF4), temp_r4);
    }
    target_02244b80(0, &target_0223a6ec, 0, 0x78);
}

