/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyTrackInstrumentToChannel ov018_021ebce4_usa_affine
#define NNS_SndPlayerSetVolume target_0208c368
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


M2C_UNK NNS_SndPlayerSetVolume();
extern M2C_UNK target_021fb128;
extern s32 target_021a2bac;
extern s32 target_021a2c50;

void ApplyTrackInstrumentToChannel(s32 arg0, s32 arg1) {
    if (arg1 != 4) {
        NNS_SndPlayerSetVolume(arg0 + 0x2348C + (arg1 * 8), ((u8 *)&target_021fb128)[M2C_FIELD(((u8 *)((target_021a2c50 + (target_021a2bac * 0x114))) + (s32)(arg1)), u8 *, 0x107)]);
        return;
    }
    NNS_SndPlayerSetVolume(arg0 + 0x234AC, ((u8 *)&target_021fb128)[M2C_FIELD(((target_021a2bac * 0x114) + target_021a2c50), u8 *, 0x10B)]);
}

