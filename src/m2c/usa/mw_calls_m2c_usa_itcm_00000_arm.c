/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawGlyphWithDefault itcm_01ff8724_usa_m2c
#define CopyClampedBufferRange itcm_01ff8488_usa_m2c
#define FlushCopyVramToCanvas itcm_01ff88b4_usa_m2c
#define CopyCanvasSurface itcm_01ff8230_usa_m2c
#define FillBufferRange itcm_01ff8398_usa_m2c
#define DrawTextWithDefault itcm_01ff8938_usa_m2c
#define CopyTilesWithDefault itcm_01ff87cc_usa_m2c
#define FlushCopyCanvasToVram itcm_01ff8740_usa_m2c
#define CopyTilesWithDefault2 itcm_01ff8898_usa_m2c
#define FlushAndDmaCopy target_02002b00
#define GetGraphicsTileBase target_02008ac0
#define InitCanvasSurface target_01ff82f0
#define FillCanvasRowWithColor target_01ff83b0
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define CopyTextGlyphsToBothScreens target_01ff8954
#define MemCopy32 target_020955c4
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


 InitCanvasSurface();
 FillCanvasRowWithColor();
 target_01ff8488();
 target_01ff8740();
 QueueCanvasToVramDmaCopy();
 target_01ff88b4();
 CopyTextGlyphsToBothScreens();
 FlushAndDmaCopy();
 MemCopy32();
extern M2C_UNK target_020c88a4;
s32 GetGraphicsTileBase();

void DrawGlyphWithDefault(void *arg0, s32 arg1, s32 arg2) {
    target_01ff8740(arg0, arg1, 0, arg2, M2C_FIELD(arg0, s32 *, 8));
}

void CopyClampedBufferRange(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_lr;
    s32 var_r4;
    u32 temp_ip;

    var_r4 = arg4;
    if (var_r4 != 0) {
        temp_lr = M2C_FIELD(arg0, s32 *, 4);
        if ((temp_lr != 0) && (var_r4 != 0)) {
            temp_ip = M2C_FIELD(arg0, u32 *, 8);
            if ((u32) (arg1 + var_r4) > temp_ip) {
                var_r4 = temp_ip - arg1;
            }
            MemCopy32(arg2 + arg3, temp_lr + arg1, var_r4);
        }
    }
}

void FlushCopyVramToCanvas(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_r4;

    temp_r4 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_r4 == 0) {
        return;
    }
    if (arg1 & 0x10) {
        FlushAndDmaCopy(&target_020c88a4, arg3 + GetGraphicsTileBase(arg1 & ~0x20), arg2 + temp_r4, arg4, 1);
    }
    if (!(arg1 & 0x20)) {
        return;
    }
    FlushAndDmaCopy(&target_020c88a4, arg3 + GetGraphicsTileBase(arg1 & ~0x10), arg2 + temp_r4, arg4, 1);
}

void * CopyCanvasSurface(void *arg0, void *arg1) {
    if ((M2C_FIELD(arg1, s32 *, 8) == M2C_FIELD(arg0, s32 *, 8)) && (M2C_FIELD(arg1, u16 *, 0x14) == M2C_FIELD(arg0, u16 *, 0x14))) {
        M2C_FIELD(arg0, s32 *, 0x18) = (s32) M2C_FIELD(arg1, s32 *, 0x18);
        M2C_FIELD(arg0, s32 *, 0x20) = (s32) M2C_FIELD(arg1, s32 *, 0x20);
        M2C_FIELD(arg0, s32 *, 0x1C) = (s32) M2C_FIELD(arg1, s32 *, 0x1C);
        M2C_FIELD(arg0, s32 *, 0x24) = (s32) M2C_FIELD(arg1, s32 *, 0x24);
        target_01ff8488(arg0, 0, M2C_FIELD(arg1, s32 *, 4), 0, M2C_FIELD(arg1, s32 *, 8));
    } else {
        M2C_FIELD(arg0, u16 *, 0x14) = (u16) M2C_FIELD(arg1, u16 *, 0x14);
        InitCanvasSurface(arg0, M2C_FIELD(arg1, s32 *, 0xC), M2C_FIELD(arg1, u32 *, 0x10));
        M2C_FIELD(arg0, s32 *, 0x18) = (s32) M2C_FIELD(arg1, s32 *, 0x18);
        M2C_FIELD(arg0, s32 *, 0x20) = (s32) M2C_FIELD(arg1, s32 *, 0x20);
        M2C_FIELD(arg0, s32 *, 0x1C) = (s32) M2C_FIELD(arg1, s32 *, 0x1C);
        M2C_FIELD(arg0, s32 *, 0x24) = (s32) M2C_FIELD(arg1, s32 *, 0x24);
        target_01ff8488(arg0, 0, M2C_FIELD(arg1, s32 *, 4), 0, M2C_FIELD(arg1, s32 *, 8));
    }
    return arg0;
}

void FillBufferRange(void *arg0, s32 arg1) {
    FillCanvasRowWithColor(arg0, 0, arg1, M2C_FIELD(arg0, s32 *, 8));
}

void DrawTextWithDefault(void *arg0, s32 arg1, s32 arg2) {
    CopyTextGlyphsToBothScreens(arg0, arg1, 0, arg2, M2C_FIELD(arg0, s32 *, 8));
}

void CopyTilesWithDefault(void *arg0, s32 arg1, s32 arg2) {
    QueueCanvasToVramDmaCopy(arg0, arg1, 0, arg2, M2C_FIELD(arg0, s32 *, 8));
}

void FlushCopyCanvasToVram(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_r4;

    temp_r4 = M2C_FIELD(arg0, s32 *, 4);
    if ((temp_r4 != 0) && (arg4 != 0)) {
        if (arg1 & 0x10) {
            FlushAndDmaCopy(&target_020c88a4, arg2 + temp_r4, arg3 + GetGraphicsTileBase(arg1 & ~0x20), arg4, 1);
        }
        if (!(arg1 & 0x20)) {
            return;
        }
        FlushAndDmaCopy(&target_020c88a4, arg2 + temp_r4, arg3 + GetGraphicsTileBase(arg1 & ~0x10), arg4, 1);
    }
}

void CopyTilesWithDefault2(void *arg0, s32 arg1, s32 arg2) {
    target_01ff88b4(arg0, arg1, 0, arg2, M2C_FIELD(arg0, s32 *, 8));
}

