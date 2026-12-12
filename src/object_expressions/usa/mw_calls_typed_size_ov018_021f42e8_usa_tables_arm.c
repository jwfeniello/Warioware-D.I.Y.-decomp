/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSongRecordPreview ov018_021f42e8_usa_tables
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define NNS_SndPlayerSetVolume target_0208c368
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define _s32_div_f target_020b3f68
#define GetCurrentSoundSelectionByte target_021f78a0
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


M2C_UNK SetSpriteAnimationIndex();
M2C_UNK SetControlVisibility();
M2C_UNK NNS_SndPlayerSetVolume();
M2C_UNK SndPlayerSetTrackPan();
M2C_UNK NNS_SndPlayerSetTempoRatio();
M2C_UNK NNS_SndArcPlayerStartSeqArcEx();
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021fef78;
extern M2C_UNK target_021fef80;
extern void *target_021a2c1c;
s16 _s32_div_f();
u32 GetCurrentSoundSelectionByte();

void StartSongRecordPreview(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_r4;
    s32 var_r0;
    u32 temp_r0;

    if (M2C_FIELD(&target_0219f010, u8 *, 0xD0) != 0) {
        temp_r4 = (arg1 * 0x114) + (s32) (target_021a2c1c + 7);
        NNS_SndArcPlayerStartSeqArcEx(arg0 + 0x2598, arg2, -1, -1, 6, (M2C_FIELD(temp_r4, u8 *, 0x10E) * 0xE) + arg3);
        NNS_SndPlayerSetVolume(arg0 + 0x2598, ((u8 *)&target_021fef80)[M2C_FIELD(temp_r4, u8 *, 0x104)]);
        SndPlayerSetTrackPan(arg0 + 0x2598, 0xFFFF, ((s8 *)&target_021fef78)[M2C_FIELD(temp_r4, u8 *, 0x109)]);
        temp_r0 = GetCurrentSoundSelectionByte(arg0);
        if (temp_r0 == -1U) {
            var_r0 = 0x78;
        } else {
            var_r0 = (temp_r0 * 0xA) + 0x3C;
        }
        NNS_SndPlayerSetTempoRatio(arg0 + 0x2598, (u16) _s32_div_f(var_r0 << 8, 0x78));
        SetControlVisibility(arg0 + 0xE424, 1);
        SetSpriteAnimationIndex(arg0 + 0xE4EC, 0x14E);
    }
}

