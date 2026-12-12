/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteEditedTextToControl ov016_021e1220_usa_m2c_sweep_sp2p4_frame_4c
#define WriteEditedText_0203b3d0 target_0203b3d0
#define DrawTwoLineTextPreview target_020416b0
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
M2C_UNK WriteEditedText_0203b3d0();
M2C_UNK DrawTwoLineTextPreview();

void WriteEditedTextToControl(s32 arg0) {
    struct {
        M2C_UNK sp0;
        u8 pad_4[72];
    } frame;


    WriteEditedText_0203b3d0(arg0 + 0xC6F4, &frame.sp0);
    DrawTwoLineTextPreview(arg0 + 0x94D8, &frame.sp0, 1);
}

