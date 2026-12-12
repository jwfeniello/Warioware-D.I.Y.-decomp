/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetTransferTimerAndCallbacks ov005_021e67b0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ClearCallbackOnTransferSelection ov005_021e7400_usa_m2c_consensus_sweep_sp2p4_aggregate
#define BeginPreviewIfReady_021e7684 ov005_021e7684_usa_m2c_consensus_sweep_sp2p4_aggregate
#define UpdatePreviewWorker target_0202c054
#define ReadTransferSelectionAndReply target_021e5a34
#define ConfigureSceneCallbacks_021e6860 target_021e6860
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
extern M2C_UNK target_02204fa0;
extern s32 target_021a2d24;
extern s32 target_021a5d24;
s32 UpdatePreviewWorker(void *, M2C_UNK *);
u8 ReadTransferSelectionAndReply(void *, s32);
void ConfigureSceneCallbacks_021e6860(void *);

void ResetTransferTimerAndCallbacks(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x28868) = 0x30;
    M2C_FIELD(arg0, Copy2 *, 0x28854) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    if (M2C_FIELD(arg0, s32 *, 0x25E4) != 1) {
        return;
    }
    ConfigureSceneCallbacks_021e6860(arg0);
}

void ClearCallbackOnTransferSelection(void *arg0) {
    u8 temp_r0;

    temp_r0 = ReadTransferSelectionAndReply(M2C_FIELD(arg0, void **, 0x28E7C), 0);
    if ((temp_r0 != 3) && (temp_r0 != 4)) {
        return;
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
}

void BeginPreviewIfReady_021e7684(void *arg0) {
    if (UpdatePreviewWorker(&target_021a2d24, &target_021a5d24) == 0) {
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x2551) = 1;
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xf58);
}

