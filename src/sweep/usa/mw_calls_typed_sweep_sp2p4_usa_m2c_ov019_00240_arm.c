/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetEditorDragCursor ov019_022011e0_usa_m2c_sweep_sp2p4_byte
#define DrawEditorRegionPreviewBox ov019_022018bc_usa_m2c_sweep_sp2p4_natural
#define SetAnimationActive target_0200ee2c
#define CopyCanvasLayerBuffer target_02012c1c
#define DrawDashedCanvasRectangle target_02013820
#define GetSpriteTileOffsetForEngine target_020168f8
#define LoadEditorBufferedTilemap target_021f825c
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
 SetAnimationActive();
 CopyCanvasLayerBuffer();
 DrawDashedCanvasRectangle();
 GetSpriteTileOffsetForEngine();
 LoadEditorBufferedTilemap();

void ResetEditorDragCursor(void *arg0, M2C_UNK arg1) {
    SetAnimationActive(((void *)arg0) + 0xC84, 0);
    M2C_FIELD(arg0, u8 *, 0x2F44) = (u8) (M2C_FIELD(arg0, u8 *, 0x2F44) & ~1);
    M2C_FIELD(arg0, u8 *, 0x37E4) = (u8) (M2C_FIELD(arg0, u8 *, 0x37E4) & ~1);
    M2C_FIELD(arg0, u8 *, 0x3AC4) = (u8) (M2C_FIELD(arg0, u8 *, 0x3AC4) & ~1);
    M2C_FIELD(arg0, u8 *, 0x3C34) = (u8) (M2C_FIELD(arg0, u8 *, 0x3C34) & ~1);
    M2C_FIELD(arg0, u8 *, 0x3DA4) = (u8) (M2C_FIELD(arg0, u8 *, 0x3DA4) & ~1);
    M2C_FIELD(arg0, u8 *, 0x3F14) = (u8) (M2C_FIELD(arg0, u8 *, 0x3F14) & ~1);
    M2C_FIELD(arg0, u8 *, 0x3954) = (u8) (M2C_FIELD(arg0, u8 *, 0x3954) & ~1);
    M2C_FIELD(arg0, s16 *, 0x1F632) = 0x80;
    M2C_FIELD(arg0, s16 *, 0x1F634) = 0x60;
    LoadEditorBufferedTilemap(arg0, arg1);
}

void DrawEditorRegionPreviewBox(void *arg0) {
    s32 sp10;

    CopyCanvasLayerBuffer(arg0 + 0x2B8F8, arg0 + 0x2B878);
    M2C_FIELD(arg0, s32 *, 0x2B910) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B918) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B914) = (s32) (M2C_FIELD(arg0, s32 *, 0x2B904) * 8);
    M2C_FIELD(arg0, s32 *, 0x2B91C) = (s32) (M2C_FIELD(arg0, s32 *, 0x2B908) * 8);
    if (M2C_FIELD(arg0, u8 *, 0x2B82C) != 0) {
        sp10 = (s32) M2C_FIELD(arg0, s32 *, 0x44) >> 0xC;
        DrawDashedCanvasRectangle(arg0 + 0x2B8F8, M2C_FIELD(arg0, s16 *, 0x2B82E) + 0x20, M2C_FIELD(arg0, s16 *, 0x2B830) + 0x20, M2C_FIELD(arg0, s16 *, 0x2B832) + 0x20, M2C_FIELD(arg0, s16 *, 0x2B834) + 0x20, 5, 3, &sp10);
    }
    GetSpriteTileOffsetForEngine(arg0 + 0x2B990);
}

