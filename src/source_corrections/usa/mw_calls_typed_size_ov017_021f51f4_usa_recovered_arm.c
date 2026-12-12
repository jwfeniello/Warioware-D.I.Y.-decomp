/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteCanvasToEditTarget ov017_021f51f4_usa_recovered
#define GetGraphicsEditTargetData target_021f5ec8
#define ReadPackedTileRegion target_01ff8ab0
#define DestructImageBuffer target_01ff81fc
#define ConstructImageBuffer target_01ff81c4
#define InitCanvasSurface target_01ff82f0
#define CopySurfacePixelRegion target_01ff84c8
#define WritePackedTileRegion target_01ff8bc4
#define ExtractSurfacePixelMask target_01ff8d74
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


extern s32 target_021a2b8c;
extern s32 target_021a2bc0;
extern s32 target_021a2bc4;
extern s32 target_021a2c84;
extern s32 target_021a2c88;
extern u32 target_021a2c94;
s32 GetGraphicsEditTargetData(u32, u32, s32);
void * DestructImageBuffer(void *);
void ConstructImageBuffer(void *);
void InitCanvasSurface(void *, s32, u32);
void CopySurfacePixelRegion(void *, s32, s32, u32, u32, void *, s32, s32);
void ReadPackedTileRegion(void *, u8 *);
void WritePackedTileRegion(void *, u8 *);
void ExtractSurfacePixelMask(void *, s8 *, s32);

void WriteCanvasToEditTarget(void *arg0) {
    struct { u32 words[10]; } sp38;
    struct { u32 words[10]; } sp10;
    s32 temp_r1;
    s32 var_r4;

    switch (target_021a2c94) {
    case 0:
        ReadPackedTileRegion(arg0 + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7), (u8 *) GetGraphicsEditTargetData((u32) arg0, target_021a2c94, target_021a2c88));
        return;
    case 1:
        var_r4 = 0;
        do {
            ReadPackedTileRegion(arg0 + 0x1CE40 + (var_r4 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7), (u8 *) GetGraphicsEditTargetData((u32) arg0, target_021a2c94, var_r4));
            var_r4 += 1;
        } while (var_r4 < 4);
        return;
    case 2:
        ExtractSurfacePixelMask(arg0 + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7), (s8 *) GetGraphicsEditTargetData((u32) arg0, target_021a2c94, target_021a2c88), 1);
        return;
    case 3:
        ConstructImageBuffer(&sp38);
        InitCanvasSurface(&sp38, 0x18, 0x10U);
        WritePackedTileRegion(&sp38, (u8 *) GetGraphicsEditTargetData((u32) arg0, target_021a2c94, target_021a2c88));
        CopySurfacePixelRegion(&sp38, target_021a2bc4 * 8, target_021a2b8c * 8, target_021a2c84 * 8, target_021a2bc0 * 8, arg0 + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7), 0, 0);
        ReadPackedTileRegion(&sp38, (u8 *) GetGraphicsEditTargetData((u32) arg0, target_021a2c94, target_021a2c88));
        DestructImageBuffer(&sp38);
        return;
    case 4:
        ConstructImageBuffer(&sp10);
        temp_r1 = (M2C_FIELD(arg0, s32 *, 0x1CD90) + 1) * 2;
        InitCanvasSurface(&sp10, temp_r1, (u32) temp_r1);
        WritePackedTileRegion(&sp10, (u8 *) GetGraphicsEditTargetData((u32) arg0, target_021a2c94, target_021a2c88));
        CopySurfacePixelRegion(&sp10, target_021a2bc4 * 8, target_021a2b8c * 8, target_021a2c84 * 8, target_021a2bc0 * 8, arg0 + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7), 0, 0);
        ReadPackedTileRegion(&sp10, (u8 *) GetGraphicsEditTargetData((u32) arg0, target_021a2c94, target_021a2c88));
        DestructImageBuffer(&sp10);
        
        return;
    case 5:
        break;
    }
}

