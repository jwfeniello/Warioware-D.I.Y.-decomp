/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocCanvasFillBuffer main_020162e4_usa_implicit_call_values
#define FreeHeapLocked target_0200274c
#define MemFill32 target_02095568
#define AllocWithFlags target_02002730
#define FillBufferRange target_01ff8398
#define SetCanvasPixel target_01ff89bc
#define FlushCopyGraphicsTiles target_020086d8
#define FillTilemapRange target_02008e20
#define FillTilemapSequence target_02009770
#define FillTilemapSequenceFlipX target_020097fc
#define FillTilemapSequenceFlipY target_020098a8
#define FillTilemapSequenceFlipXY target_02009940
#define DrawPatternPixel target_02012dc8
#define StampCanvasBrush target_02012e3c
#define MemCopy32 target_020955c4
#define DrawCanvasLine target_0201321c
#define DrawCanvasPatternLine target_02013320
#define LoadFile target_02001304
#define GetBackgroundLayerIndex target_02009c9c
#define GetSpriteTileOffset target_02016d7c
#define GetMainSpriteTileOffset target_02016e48
#define GetSubSpriteTileOffset target_02016ef8
#define Abs_020a7c54 target_020a7c54
#define _s32_div_f target_020b3f68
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
M2C_UNK FillBufferRange();
M2C_UNK SetCanvasPixel();
M2C_UNK FreeHeapLocked();
M2C_UNK FlushCopyGraphicsTiles();
M2C_UNK FillTilemapRange();
M2C_UNK FillTilemapSequence();
M2C_UNK FillTilemapSequenceFlipX();
M2C_UNK FillTilemapSequenceFlipY();
M2C_UNK FillTilemapSequenceFlipXY();
M2C_UNK DrawPatternPixel();
M2C_UNK StampCanvasBrush();
M2C_UNK MemFill32();
M2C_UNK MemCopy32();
extern M2C_UNK target_021a0ad0;
extern s32 DrawCanvasLine();
extern s32 DrawCanvasPatternLine();
s32 LoadFile();
s32 GetBackgroundLayerIndex();
s32 target_0201567c();
s32 GetSpriteTileOffset();
s32 GetMainSpriteTileOffset();
s32 GetSubSpriteTileOffset();
s32 Abs_020a7c54();
s32 _s32_div_f();
void * AllocWithFlags();

void AllocCanvasFillBuffer(void *arg0, s32 arg1) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r1;
    s32 var_r3;

    if (M2C_FIELD(arg0, s32 *, 0x6C) != 0) {
        FreeHeapLocked(M2C_FIELD(arg0, s32 *, 0x6C));
        M2C_FIELD(arg0, s32 *, 0x6C) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x70) != 0) {
        FreeHeapLocked(M2C_FIELD(arg0, s32 *, 0x70));
        M2C_FIELD(arg0, s32 *, 0x70) = 0;
    }
    if (M2C_FIELD(arg0, void **, 0x64) != NULL) {
        FreeHeapLocked(M2C_FIELD(arg0, void **, 0x64));
        M2C_FIELD(arg0, void **, 0x64) = NULL;
    }
    if (M2C_FIELD(arg0, void **, 0x68) != NULL) {
        FreeHeapLocked(M2C_FIELD(arg0, void **, 0x68));
        M2C_FIELD(arg0, void **, 0x68) = NULL;
    }
    M2C_FIELD(arg0, s32 *, 0x78) = arg1;
    M2C_FIELD(arg0, s32 *, 0x40) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C) - M2C_FIELD(arg0, s32 *, 0x18));
    var_r3 = 1;
    M2C_FIELD(arg0, s32 *, 0x44) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) - M2C_FIELD(arg0, s32 *, 0x20));
    M2C_FIELD(arg0, s32 *, 0x3C) = 0;
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0x60) = 1;
    temp_r1 = M2C_FIELD(arg0, s32 *, 0x40);
    temp_r0 = (s32) (temp_r1 + ((u32) (temp_r1 >> 3) >> 0x1C)) >> 4;
    if (temp_r0 > 1) {
        var_r3 = temp_r0;
    }
    temp_r0_2 = var_r3 * 8;
    M2C_FIELD(arg0, s32 *, 0x48) = temp_r0_2;
    M2C_FIELD(arg0, void **, 0x64) = AllocWithFlags(temp_r0_2 * 4, 0);
    M2C_FIELD(arg0, void **, 0x68) = AllocWithFlags(M2C_FIELD(arg0, s32 *, 0x48) * 4, 0);
    MemFill32(0, M2C_FIELD(arg0, void **, 0x64), M2C_FIELD(arg0, s32 *, 0x48) * 4);
    MemFill32(0, M2C_FIELD(arg0, void **, 0x68), M2C_FIELD(arg0, s32 *, 0x48) * 4);
}
