/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructWidget_02012898 main_02012898_usa_m2c
#define ClampInt_0201217c main_0201217c_usa_m2c
#define DestructWidget_020129c0 main_020129c0_usa_m2c
#define DestructWidget_02012968 main_02012968_usa_m2c
#define CopyCanvasLayerBuffer main_02012c1c_usa_m2c
#define GetTiledPixelAddress main_02012d9c_usa_m2c
#define FreeHeapLocked target_0200274c
#define DestroySoundHandle target_02005b70
#define DoNothing_02009ec8 target_02009ec8
#define DestroyMemberAt20 target_0200cd04
#define CopyClampedBufferRange target_01ff8488
#define InitCanvasSurface target_01ff82f0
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
 CopyClampedBufferRange();
 FreeHeapLocked();
 DestroySoundHandle();
 DoNothing_02009ec8();
 DestroyMemberAt20();

s32 DestructWidget_02012898(s32 arg0) {
    DoNothing_02009ec8(arg0 + 0xC8);
    DestroySoundHandle(arg0 + 0xC0);
    DestroyMemberAt20(arg0 + 0x24);
    return arg0;
}

void ClampInt_0201217c(s32 *arg0, s32 arg1, s32 arg2) {
    if ((s32) *arg0 < arg1) {
        *arg0 = arg1;
    }
    if ((s32) *arg0 > arg2) {
        *arg0 = arg2;
    }
}

s32 DestructWidget_020129c0(s32 arg0) {
    DoNothing_02009ec8(arg0 + 0xC8);
    DestroySoundHandle(arg0 + 0xC0);
    DestroyMemberAt20(arg0 + 0x24);
    return arg0;
}

s32 DestructWidget_02012968(s32 arg0) {
    DoNothing_02009ec8(arg0 + 0xC8);
    DestroySoundHandle(arg0 + 0xC0);
    DestroyMemberAt20(arg0 + 0x24);
    return arg0;
}

M2C_UNK * CopyCanvasLayerBuffer(M2C_UNK *arg0, void *arg1) {
    if ((M2C_FIELD(arg1, s32 *, 8) == M2C_FIELD(arg0, s32 *, 8)) && (M2C_FIELD(arg1, u16 *, 0x14) == M2C_FIELD(arg0, u16 *, 0x14))) {
        M2C_FIELD(arg0, s32 *, 0x18) = (s32) M2C_FIELD(arg1, s32 *, 0x18);
        M2C_FIELD(arg0, s32 *, 0x20) = (s32) M2C_FIELD(arg1, s32 *, 0x20);
        M2C_FIELD(arg0, s32 *, 0x1C) = (s32) M2C_FIELD(arg1, s32 *, 0x1C);
        M2C_FIELD(arg0, s32 *, 0x24) = (s32) M2C_FIELD(arg1, s32 *, 0x24);
        CopyClampedBufferRange(arg0, 0, M2C_FIELD(arg1, s32 *, 4), 0, M2C_FIELD(arg1, s32 *, 8));
    } else {
        M2C_FIELD(arg0, u16 *, 0x14) = (u16) M2C_FIELD(arg1, u16 *, 0x14);
        InitCanvasSurface(arg0, M2C_FIELD(arg1, s32 *, 0xC), M2C_FIELD(arg1, s32 *, 0x10));
        M2C_FIELD(arg0, s32 *, 0x18) = (s32) M2C_FIELD(arg1, s32 *, 0x18);
        M2C_FIELD(arg0, s32 *, 0x20) = (s32) M2C_FIELD(arg1, s32 *, 0x20);
        M2C_FIELD(arg0, s32 *, 0x1C) = (s32) M2C_FIELD(arg1, s32 *, 0x1C);
        M2C_FIELD(arg0, s32 *, 0x24) = (s32) M2C_FIELD(arg1, s32 *, 0x24);
        CopyClampedBufferRange(arg0, 0, M2C_FIELD(arg1, s32 *, 4), 0, M2C_FIELD(arg1, s32 *, 8));
    }
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) M2C_FIELD(arg1, s32 *, 0x28);
    if (M2C_FIELD(arg0, s32 *, 0x64) != 0) {
        FreeHeapLocked();
        M2C_FIELD(arg0, s32 *, 0x64) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x68) != 0) {
        FreeHeapLocked();
        M2C_FIELD(arg0, s32 *, 0x68) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x6C) != 0) {
        FreeHeapLocked();
        M2C_FIELD(arg0, s32 *, 0x6C) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x70) != 0) {
        FreeHeapLocked();
        M2C_FIELD(arg0, s32 *, 0x70) = 0;
    }
    return arg0;
}

s32 GetTiledPixelAddress(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return arg0 + ((((arg2 >> 3) << 6) * arg3) + ((arg1 & 7) + ((arg1 >> 3) << 6)) + ((u32) (arg2 << 0x1D) >> 0x1A));
}

