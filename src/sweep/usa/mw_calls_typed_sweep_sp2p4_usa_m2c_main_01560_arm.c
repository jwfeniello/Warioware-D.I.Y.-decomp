/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSpriteSlotAtIndex main_02033b4c_usa_m2c_sweep_sp2p4_byte
#define WriteTileRegionIfLoaded main_0203416c_usa_m2c_sweep_sp2p4_byte
#define WritePackedTileRegion target_01ff8bc4
#define SetObjectAnimationPreviewParams target_02032f98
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 WritePackedTileRegion();
 SetObjectAnimationPreviewParams();

void InitSpriteSlotAtIndex(void *arg0, s32 arg1, M2C_UNK arg2, s32 arg3, s16 arg4, s16 arg5, u8 arg6) {
    s32 temp_r1;
    s32 temp_r5;
    void *temp_r3;

    temp_r1 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_r1 == 0) {
        return;
    }
    temp_r5 = arg1 * 0x118;
    SetObjectAnimationPreviewParams(((void *)arg0) + 0x18 + temp_r5, temp_r1, arg1, arg2, arg3);
    temp_r3 = ((void *)arg0) + temp_r5;
    M2C_FIELD(temp_r3, s32 *, 0xE8) = (s32) M2C_FIELD(arg0, s32 *, 0xC);
    M2C_FIELD(temp_r3, s16 *, 0x2C) = (s16) (arg4 + 0x20);
    M2C_FIELD(temp_r3, s16 *, 0x2E) = (s16) (arg5 + 0x20);
    M2C_FIELD(temp_r3, u8 *, 0x119) = arg6;
    M2C_FIELD(temp_r3, u8 *, 0x11A) = (u8) M2C_FIELD(arg0, u8 *, 8);
    M2C_FIELD(temp_r3, u8 *, 0x11B) = (u8) M2C_FIELD(arg0, u8 *, 9);
}

void WriteTileRegionIfLoaded(void *arg0) {
    s32 temp_r1;

    temp_r1 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_r1 == 0) {
        return;
    }
    WritePackedTileRegion(((void *)arg0) + 0x10EC, temp_r1 + 0x100);
}

