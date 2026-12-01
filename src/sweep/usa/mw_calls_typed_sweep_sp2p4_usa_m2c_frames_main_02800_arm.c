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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
M2C_UNK target_02050140();
extern s32 target_020716c4();
u32 target_02050664();

void main_020726ec_usa_m2c_sweep_sp2p4_frame_584(void *arg0) {
    struct {
        u8 sp8;
        u8 pad_9[1399];
        s32 sp580;
    } frame;



    frame.sp580 = 0;
    target_020716c4(&frame.sp8, 8, arg0 + 0x84);
    target_02050140(M2C_FIELD(arg0, s32 *, 0), &frame.sp8, frame.sp580, 0, arg0 + 0xCC, 8);
    M2C_FIELD(arg0, u32 *, 0xB0) = target_02050664();
}

