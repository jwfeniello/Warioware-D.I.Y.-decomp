/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyObjectFrameTilesToCanvas main_0202cf38_usa_m2c_sweep_sp2p4_frame_38_s
#define CopyObjectFrameTileRegion main_0202cfec_usa_m2c_sweep_sp2p4_frame_30_s
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define ReadPackedTileRegion target_01ff8ab0
#define WritePackedTileRegion target_01ff8bc4
#define GetObjectAnimationByte target_02030fec
#define GetObjectFrameTiles_02031498 target_02031498
#define FillTileRect target_01ff842c
#define CopySurfacePixelRegion target_01ff84c8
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
M2C_UNK ConstructImageBuffer();
M2C_UNK DestructImageBuffer();
M2C_UNK InitCanvasSurface();
M2C_UNK FillTileRect();
M2C_UNK CopySurfacePixelRegion();
M2C_UNK ReadPackedTileRegion();
M2C_UNK WritePackedTileRegion();
s32 GetObjectAnimationByte();
s32 GetObjectFrameTiles_02031498();

void CopyObjectFrameTilesToCanvas(s32 arg0, void *arg1, s32 arg2, M2C_UNK arg3, s32 arg4, s32 arg5, s32 arg6) {
    struct {
        M2C_UNK sp10;
        u8 pad_14[36];
    } frame;

    s32 temp_r0;
    s32 temp_r6;

    temp_r6 = (GetObjectAnimationByte(arg0, arg2) + 1) * 2;
    temp_r0 = GetObjectFrameTiles_02031498(arg0, arg2, arg3, arg4);
    if (temp_r0 != 0) {
        ConstructImageBuffer(&frame.sp10);
        InitCanvasSurface(&frame.sp10, temp_r6, temp_r6);
        WritePackedTileRegion(&frame.sp10, temp_r0);
        CopySurfacePixelRegion(&frame.sp10, arg5, arg6, M2C_FIELD(arg1, s32 *, 0xC) * 8, M2C_FIELD(arg1, s32 *, 0x10) * 8, arg1, 0, 0);
        ReadPackedTileRegion(&frame.sp10, temp_r0);
        DestructImageBuffer(&frame.sp10);
    }
}

void CopyObjectFrameTileRegion(s32 arg0, s32 arg1, M2C_UNK arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    struct {
        M2C_UNK sp8;
        u8 pad_c[36];
    } frame;

    s32 temp_r0;
    s32 temp_r5;

    temp_r5 = (GetObjectAnimationByte() + 1) * 2;
    temp_r0 = GetObjectFrameTiles_02031498(arg0, arg1, arg2, arg3);
    if (temp_r0 != 0) {
        ConstructImageBuffer(&frame.sp8);
        InitCanvasSurface(&frame.sp8, temp_r5, temp_r5);
        WritePackedTileRegion(&frame.sp8, temp_r0);
        FillTileRect(&frame.sp8, arg4, arg5, arg6, arg7, 0);
        ReadPackedTileRegion(&frame.sp8, temp_r0);
        DestructImageBuffer(&frame.sp8);
    }
}

