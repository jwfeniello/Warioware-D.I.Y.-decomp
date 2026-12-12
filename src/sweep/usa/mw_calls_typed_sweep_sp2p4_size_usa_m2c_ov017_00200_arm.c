/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveFrameBuffersToBackup ov017_021f57ac_usa_m2c_sweep_sp2p4_byte_s
#define RestoreFrameBuffersFromBackup ov017_021f5800_usa_m2c_sweep_sp2p4_byte_s
#define CopyCanvasLayerBuffer target_02012c1c
#define GetSpriteTileOffsetForEngine target_020168f8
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
 CopyCanvasLayerBuffer();
 GetSpriteTileOffsetForEngine();

void SaveFrameBuffersToBackup(void *arg0) {
    s32 var_r6;

    var_r6 = 0;
    do {
        CopyCanvasLayerBuffer(((void *)arg0) + 0x1DB40 + (var_r6 << 7), ((void *)arg0) + 0x1CE40 + (var_r6 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7));
        GetSpriteTileOffsetForEngine((var_r6 * 0xC) + (((void *)arg0) + 0x1CE04));
        var_r6 += 1;
    } while (var_r6 < 4);
}

void RestoreFrameBuffersFromBackup(void *arg0) {
    s32 var_r5;

    var_r5 = 0;
    do {
        CopyCanvasLayerBuffer(((void *)arg0) + 0x1CE40 + (var_r5 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7), ((void *)arg0) + 0x1DB40 + (var_r5 << 7));
        GetSpriteTileOffsetForEngine((var_r5 * 0xC) + (((void *)arg0) + 0x1CE04));
        var_r5 += 1;
    } while (var_r5 < 4);
}

