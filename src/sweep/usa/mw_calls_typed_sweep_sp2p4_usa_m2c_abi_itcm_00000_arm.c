/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadCanvasCharFileWithFormat itcm_01ff8540_usa_m2c_abi_sweep_sp2p4_natural
#define LoadCanvasCharFile itcm_01ff863c_usa_m2c_abi_sweep_sp2p4_natural
#define FreeHeapLocked target_0200274c
#define RegisterGraphicsResourceData target_02095860
#define LoadFile target_02001304
#define AllocWithFlags target_02002730
#define InitCanvasSurface target_01ff82f0
#define CopyClampedBufferRange target_01ff8488
#define FindBlockCHARAndInit target_020884bc
#define FindBlockCHARAndInitAlt target_02088508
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
M2C_UNK FreeHeapLocked();
M2C_UNK FindBlockCHARAndInit();
M2C_UNK FindBlockCHARAndInitAlt();
M2C_UNK RegisterGraphicsResourceData();
u32 * LoadFile();
u32 * AllocWithFlags();
void InitCanvasSurface();
void CopyClampedBufferRange();

s32 LoadCanvasCharFileWithFormat(void *arg0, M2C_UNK arg1, s32 arg2, s32 arg3) {
    void *sp4;
    s32 temp_r0_2;
    u32 *temp_r0;
    u32 *var_r4;

    sp4 = NULL;
    var_r4 = LoadFile(arg1, 0);
    if (arg3 != 0) {
        temp_r0 = AllocWithFlags((u32) *var_r4 >> 8, 0);
        RegisterGraphicsResourceData(var_r4, temp_r0);
        if (var_r4 != NULL) {
            FreeHeapLocked(var_r4);
        }
        var_r4 = temp_r0;
    }
    FindBlockCHARAndInitAlt(var_r4, &sp4);
    temp_r0_2 = M2C_FIELD(sp4, s32 *, 4);
    switch (temp_r0_2) {
    case 4:
        M2C_FIELD(arg0, s16 *, 0x14) = 1;
        break;
    case 3:
        M2C_FIELD(arg0, s16 *, 0x14) = 0;
        break;
    }
    if (M2C_FIELD(arg0, s32 *, 4) == 0) {
        InitCanvasSurface(arg0, (s32) M2C_FIELD(sp4, u16 *, 2), (u32) M2C_FIELD(sp4, u16 *, 0));
    }
    CopyClampedBufferRange(arg0, arg2, M2C_FIELD(sp4, s32 *, 0x14), 0, M2C_FIELD(sp4, s32 *, 0x10));
    if (var_r4 != NULL) {
        FreeHeapLocked(var_r4);
    }
    return M2C_FIELD(sp4, s32 *, 0x10);
}

s32 LoadCanvasCharFile(void *arg0, M2C_UNK arg1, s32 arg2, s32 arg3) {
    void *sp4;
    u32 *temp_r0;
    u32 *var_r4;

    sp4 = NULL;
    var_r4 = LoadFile(arg1, 0);
    if (arg3 != 0) {
        temp_r0 = AllocWithFlags((u32) *var_r4 >> 8, 0);
        RegisterGraphicsResourceData(var_r4, temp_r0);
        if (var_r4 != NULL) {
            FreeHeapLocked(var_r4);
        }
        var_r4 = temp_r0;
    }
    FindBlockCHARAndInit(var_r4, &sp4);
    M2C_FIELD(arg0, s16 *, 0x14) = 0;
    if (M2C_FIELD(arg0, s32 *, 4) == 0) {
        InitCanvasSurface(arg0, 0x20, (u32) (M2C_FIELD(sp4, s32 *, 0x10) + 0x3FF) >> 0xA);
    }
    CopyClampedBufferRange(arg0, arg2, M2C_FIELD(sp4, s32 *, 0x14), 0, M2C_FIELD(sp4, s32 *, 0x10));
    if (var_r4 != NULL) {
        FreeHeapLocked(var_r4);
    }
    return M2C_FIELD(sp4, s32 *, 0x10);
}

