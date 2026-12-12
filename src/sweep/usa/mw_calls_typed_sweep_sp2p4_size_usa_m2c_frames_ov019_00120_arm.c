/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawAllObjectSlotPreviews ov019_021f18cc_usa_m2c_sweep_sp2p4_frame_2c_s
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define FindObjectSlotIndex target_02030f50
#define DrawObjectSlotPreview target_021f1960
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
M2C_UNK ConstructImageBuffer();
M2C_UNK DestructImageBuffer();
M2C_UNK InitCanvasSurface();
M2C_UNK FillBufferRange();
extern M2C_UNK target_021cad24;
void * FindObjectSlotIndex();
void DrawObjectSlotPreview();

void DrawAllObjectSlotPreviews(s32 arg0) {
    struct {
        M2C_UNK sp4;
        u8 pad_8[36];
    } frame;

    s32 var_r4;

    ConstructImageBuffer(&frame.sp4);
    InitCanvasSurface(&frame.sp4, 4, 4);
    FillBufferRange(&frame.sp4, 0);
    var_r4 = 0;
    do {
        DrawObjectSlotPreview(arg0, &frame.sp4, var_r4, FindObjectSlotIndex(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), var_r4), ((var_r4 + 1) * 0x170) + (arg0 + 0xAAD0));
        var_r4 += 1;
    } while (var_r4 < 0xF);
    DestructImageBuffer(&frame.sp4);
}

