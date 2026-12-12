/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawDashedCanvasRectangle main_02013820_usa_context
#define FreeCanvasToolBuffer main_02015e9c_usa_context
#define UpdateBurstParticleTool main_020163fc_usa_context
#define FreeHeapLocked target_0200274c
#define DrawDashedCanvasLine target_0201351c
#define FillBufferRange target_01ff8398
#define CopyTiledPixelRegion_02015f54 target_02015f54
#define UpdateBurstParticles target_020164bc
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


 FillBufferRange();
 FreeHeapLocked();
 DrawDashedCanvasLine();
extern s32 CopyTiledPixelRegion_02015f54();
extern s32 UpdateBurstParticles();

void DrawDashedCanvasRectangle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    DrawDashedCanvasLine(arg0, arg1, arg2, arg3, arg2, arg5, arg6, (s32 *) arg7);
    DrawDashedCanvasLine(arg0, arg3, arg2, arg3, arg4, arg5, arg6, (s32 *) arg7);
    DrawDashedCanvasLine(arg0, arg3, arg4, arg1, arg4, arg5, arg6, (s32 *) arg7);
    DrawDashedCanvasLine(arg0, arg1, arg4, arg1, arg2, arg5, arg6, (s32 *) arg7);
}

s32 FreeCanvasToolBuffer(void *arg0) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;

    if (M2C_FIELD(arg0, u16 *, 0x14) == 0) {
        return 1;
    }
    if (M2C_FIELD(arg0, s32 *, 0x6C) == 0) {
        return 1;
    }
    if (M2C_FIELD(arg0, s32 *, 0x70) == 0) {
        return 1;
    }
    if (M2C_FIELD(arg0, s32 *, 0x64) == 0) {
        return 1;
    }
    if (CopyTiledPixelRegion_02015f54(arg0) != 0) {
        FillBufferRange(arg0, M2C_FIELD(arg0, s32 *, 0x78));
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x6C);
        if (temp_r0 != 0) {
            FreeHeapLocked(temp_r0);
            M2C_FIELD(arg0, s32 *, 0x6C) = 0;
        }
        temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x70);
        if (temp_r0_2 != 0) {
            FreeHeapLocked(temp_r0_2);
            M2C_FIELD(arg0, s32 *, 0x70) = 0;
        }
        temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x64);
        if (temp_r0_3 != 0) {
            FreeHeapLocked(temp_r0_3);
            M2C_FIELD(arg0, s32 *, 0x64) = 0;
        }
        return 1;
    }
    return 0;
}

s32 UpdateBurstParticleTool(void *arg0) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;

    if (M2C_FIELD(arg0, u16 *, 0x14) == 0) {
        return 1;
    }
    if (M2C_FIELD(arg0, s32 *, 0x64) == 0) {
        return 1;
    }
    if (M2C_FIELD(arg0, s32 *, 0x68) == 0) {
        return 1;
    }
    if (UpdateBurstParticles(arg0) != 0) {
        FillBufferRange(arg0, M2C_FIELD(arg0, s32 *, 0x78));
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x6C);
        if (temp_r0 != 0) {
            FreeHeapLocked(temp_r0);
            M2C_FIELD(arg0, s32 *, 0x6C) = 0;
        }
        temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x70);
        if (temp_r0_2 != 0) {
            FreeHeapLocked(temp_r0_2);
            M2C_FIELD(arg0, s32 *, 0x70) = 0;
        }
        temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x64);
        if (temp_r0_3 != 0) {
            FreeHeapLocked(temp_r0_3);
            M2C_FIELD(arg0, s32 *, 0x64) = 0;
        }
        temp_r0_4 = M2C_FIELD(arg0, s32 *, 0x68);
        if (temp_r0_4 != 0) {
            FreeHeapLocked(temp_r0_4);
            M2C_FIELD(arg0, s32 *, 0x68) = 0;
        }
        return 1;
    }
    return 0;
}

