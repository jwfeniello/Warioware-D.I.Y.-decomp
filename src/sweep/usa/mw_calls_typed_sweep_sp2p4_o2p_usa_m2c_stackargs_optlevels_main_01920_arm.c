/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitWidgetGroupCanvas main_0204436c_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define AttachChildToVector_02010eb0 target_02010eb0
#define LoadCanvasCharFile target_01ff863c
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define GetSpriteTileNumber target_0200aa84
#define CopyClampedBufferRange target_01ff8488
#define LoadTwoResources target_0200136c
#define SetRect_0203734c target_0203734c
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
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
extern s32 target_020c21b0;
extern s32 target_020c21f8;
extern s32 target_020c2208;
extern s32 target_021a0a38;
s32 LoadCanvasCharFile(void *, M2C_UNK *, s32, s32);
s32 GetSpriteTileNumber(void *);
void InitCanvasSurface(void *, s32, u32);
void FillBufferRange(void *, s32);
void CopyClampedBufferRange(void *, s32, s32, s32, s32);
void LoadTwoResources(M2C_UNK *);
void AttachChildToVector_02010eb0(void *, void *);
void SetRect_0203734c(M2C_UNK *, M2C_UNK *, M2C_UNK *, s32, s32);
void NNS_G2dCharCanvasInitForOBJ1D(M2C_UNK *, s32, s32, s32, s32);

void InitWidgetGroupCanvas(void *arg0) {
    s32 outgoing_0;
    s32 temp_r1;
    s32 var_r7;
    s32 var_r8;

    LoadTwoResources(&target_020c21b0);
    AttachChildToVector_02010eb0(arg0 + 0x1A8, arg0 + 0x280);
    AttachChildToVector_02010eb0(arg0 + 0x1A8, arg0 + 0x3F0);
    AttachChildToVector_02010eb0(arg0 + 0x1A8, arg0 + 0x560);
    AttachChildToVector_02010eb0(arg0 + 0x560, arg0 + 0x638);
    AttachChildToVector_02010eb0(arg0 + 0x560, arg0 + 0x7A8);
    AttachChildToVector_02010eb0(arg0 + 0x560, arg0 + 0x918);
    AttachChildToVector_02010eb0(arg0 + 0x560, arg0 + 0xA88);
    var_r8 = 0;
    do {
        AttachChildToVector_02010eb0(arg0 + 0xA88, (void *) ((var_r8 * 0x170) + (s32) (arg0 + 0xB60)));
        var_r8 += 1;
    } while (var_r8 < 2);
    var_r7 = 0;
    do {
        AttachChildToVector_02010eb0(arg0 + 0xE40, (void *) ((var_r7 * 0x170) + (s32) (arg0 + 0xF18)));
        var_r7 += 1;
    } while (var_r7 < 3);
    AttachChildToVector_02010eb0(arg0, arg0 + 0x1A8);
    AttachChildToVector_02010eb0(arg0, arg0 + 0xE40);
    temp_r1 = GetSpriteTileNumber(arg0 + 0x700) << 7;
    M2C_FIELD(arg0, s32 *, 0x1A0) = (s32) (temp_r1 + 0x06600000);
    M2C_FIELD(arg0, s32 *, 0x1A4) = (s32) (temp_r1 + 0x06400000);
    InitCanvasSurface(arg0 + 0xD8, 0x18, 4U);
    FillBufferRange(arg0 + 0xD8, 0);
    outgoing_0 = 0xC00;
    CopyClampedBufferRange(arg0 + 0xD8, 0, M2C_FIELD(arg0, s32 *, 0x1A4), 0, outgoing_0);
    InitCanvasSurface(arg0 + 0x100, 0x18, 4U);
    FillBufferRange(arg0 + 0x100, 0);
    LoadCanvasCharFile(arg0 + 0x128, &target_020c21f8, 0, 0);
    LoadCanvasCharFile(arg0 + 0x150, &target_020c2208, 0, 0);
    outgoing_0 = 4;
    NNS_G2dCharCanvasInitForOBJ1D(arg0 + 0x178, M2C_FIELD(arg0, s32 *, 0x1A0), 0x18, 4, outgoing_0);
    outgoing_0 = 1;
    SetRect_0203734c(arg0 + 0x190, arg0 + 0x178, &target_021a0a38, 0, outgoing_0);
}

