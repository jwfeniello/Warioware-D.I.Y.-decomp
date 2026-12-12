/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTransferMessageBuffer ov005_02202524_usa_m2c_stackargs_sweep_sp2p4_natural
#define UpdateTransferEntrySprites ov005_022026c4_usa_m2c_stackargs_sweep_sp2p4_natural
#define GetTransferRecordPayloadBuffer ov005_02202954_usa_m2c_stackargs_sweep_sp2p4_natural
#define GetTransferPromptPayloadBuffer ov005_022029dc_usa_m2c_stackargs_sweep_sp2p4_natural
#define GetTransferBuffer_02202904 target_02202904
#define GetTransferBuffer_0220298c target_0220298c
#define MoveTransferPromptCursor target_022026f8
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
extern s32 target_021a5d24;
extern s32 target_021a5d40;
void * GetTransferBuffer_02202904(void *, void **, s32 *);
void * GetTransferBuffer_0220298c(void *, void **, s32 *);
void MoveTransferPromptCursor(void *, void *, s32);

s32 * GetTransferMessageBuffer(void *arg0, s32 arg1) {
    s32 *var_r0;

    var_r0 = NULL;
    switch (arg1) {
    case 2:
        M2C_FIELD(&target_021a5d24, s8 *, 0x34) = 0;
        var_r0 = &target_021a5d40;
        
    default:
        return var_r0;
    case 0:
        M2C_FIELD(&target_021a5d24, s8 *, 0x34) = 0;
        return &target_021a5d40;
    case 1:
        M2C_FIELD(&target_021a5d24, s8 *, 0x34) = 0;
        return &target_021a5d40;
    }
}

void UpdateTransferEntrySprites(void *arg0, void *arg1) {
    s32 var_r4;

    if (arg1 == NULL) {
        return;
    }
    var_r4 = 0;
    do {
        MoveTransferPromptCursor(arg0, arg1, var_r4);
        var_r4 += 1;
    } while (var_r4 < 4);
}

s32 GetTransferRecordPayloadBuffer(void *arg0, void **arg1, s32 *arg2) {
    s32 sp0;
    s32 temp_r0;

    sp0 = 0;
    temp_r0 = GetTransferBuffer_02202904(arg0, arg1, &sp0) + 0x100;
    if (arg2 != NULL) {
        *arg2 = sp0 - 0x100;
    }
    return temp_r0;
}

s32 GetTransferPromptPayloadBuffer(void *arg0, void **arg1, s32 *arg2) {
    s32 sp0;
    s32 temp_r0;

    sp0 = 0;
    temp_r0 = GetTransferBuffer_0220298c(arg0, arg1, &sp0) + 0x100;
    if (arg2 != NULL) {
        *arg2 = sp0 - 0x100;
    }
    return temp_r0;
}

