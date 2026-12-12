/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshGraphicsEditorState ov017_021eca68_usa_m2c_consensus_sweep_sp2p4_byte
#define SetEntryAnimationIfChanged target_02011994
#define SetGraphicsEditorControlsFlag target_021ec958
#define DrawGraphicsEditorBrushPanel_021f33b0 target_021f33b0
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
extern M2C_UNK target_020c94f4;
void SetEntryAnimationIfChanged(void *, s32, s32);
void SetGraphicsEditorControlsFlag(void *, s32);
void DrawGraphicsEditorBrushPanel_021f33b0(void *);

void RefreshGraphicsEditorState(void *arg0) {
    SetGraphicsEditorControlsFlag(arg0, 0);
    M2C_FIELD(arg0, u8 *, 0x1CDA5) = (u8) M2C_FIELD(arg0, u8 *, 0x1CDA6);
    DrawGraphicsEditorBrushPanel_021f33b0(arg0);
    M2C_FIELD(&target_020c94f4, s32 *, 0x114) = 0;
    if (M2C_FIELD(arg0, u8 *, 0x1CDCF) == 0) {
        return;
    }
    SetEntryAnimationIfChanged(((void *)arg0) + 0x9098, 1, 0);
}

