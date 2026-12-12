/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSoundPlayerPanFromPosition main_02033f14_usa_narrow_args
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define SndPlayerSetTrackPan target_0208c3d0_a2397056289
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


s32 NNS_SndArcPlayerStartSeqArcEx(s32, s32, s32, s32, s32, s32);
void target_0208c3d0(void **, s32, s8);

void SetSoundPlayerPanFromPosition(s32 arg0, s32 arg1, s32 arg2) {
    extern void SndPlayerSetTrackPan(void **, s32, s32);
    s32 outgoing_4;
    s32 outgoing_0;
    s32 var_r4;

    var_r4 = ((s32) (arg2 + 0x20) >> 1) - 0x40;
    if (var_r4 < -0x80) {
        var_r4 = -0x80;
    }
    outgoing_0 = 7;
    outgoing_4 = arg1;
    if (var_r4 > 0x7F) {
        var_r4 = 0x7F;
    }
    NNS_SndArcPlayerStartSeqArcEx(arg0 + 0x10C8, 7, -1, -1, outgoing_0, outgoing_4);
    SndPlayerSetTrackPan(arg0 + 0x10C8, 0xFFFF, var_r4);
}

