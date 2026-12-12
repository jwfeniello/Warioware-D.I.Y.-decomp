/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowCreationModeControl ov012_021df8bc_usa_m2c_consensus_sweep_sp2p4_aggregate
#define AnimateCreationModePanelTilemap ov012_021e3114_usa_m2c_consensus_sweep_sp2p4_aggregate
#define CopyTilemap target_02008fe0
#define ShowControlWithParams target_02012198
#define AnimateCreationModePanels target_021e2da4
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021a0b20;
extern s32 target_021a2bd4;
extern s32 target_021a2ca4;
extern s32 target_021a2ca8;
extern s32 target_021a2cb0;
extern s32 target_021a2cb4;
extern u8 target_021a2b66;
void CopyTilemap(void *, s32, s32, void *);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void target_021e00d8(void *);
void AnimateCreationModePanels(void *);

void ShowCreationModeControl(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), s32 *, 0x74) != 0x1C) {
        target_021a2cb0 = 0;
        target_021a2cb4 = 1;
        target_021a2b66 = 0;
        target_021a2ca8 = 0;
        target_021a2ca4 = 0;
        target_021a2bd4 = 0;
    }
    target_021e00d8(arg0);
    ShowControlWithParams(arg0 + 0x1E414, 1, 0x10, 1, 1U);
    M2C_FIELD(arg0, Copy2 *, 0x1e4c8) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
}

void AnimateCreationModePanelTilemap(void *arg0) {
    s32 temp_r2;
    s32 temp_r2_2;

    temp_r2 = M2C_FIELD(arg0, s32 *, 0x182F8);
    CopyTilemap(&target_021a0b20, 4, 4, (void *) (((((s32) (temp_r2 + ((u32) (temp_r2 >> 0xB) >> 0x14)) >> 0xE) & 1) * 0x14) + (s32) (arg0 + 0x2834)));
    temp_r2_2 = M2C_FIELD(arg0, s32 *, 0x182F8);
    if ((s32) ((s32) (temp_r2_2 + ((u32) (temp_r2_2 >> 0xB) >> 0x14)) >> 0xC) < 0x1E) {
        return;
    }
    M2C_FIELD(arg0, Copy2 *, 0x18348) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    AnimateCreationModePanels(arg0);
}

