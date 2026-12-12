/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRecordSlotPreview ov028_021df540_usa_layout
#define gBgLayers target_021a0ad0
#define FillTilemapRange target_02008e20
#define GetRecordSlotData target_02032274
#define GetSpriteTileOffsetForEngine target_020168f8_a2
#define DrawTileGraphicToLayers target_020169b0_a7
#define FillCanvas target_01ff8398
#define DrawScaledTileMask target_01ff8f88
#define DrawTiledWindow target_0200910c
#define SetEntryAnimation target_02011960
#define InitPreviewDescriptor target_02016854
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_021a0b0c;
extern s32 gBgLayers;
s32 GetRecordSlotData(s32, s32);
void  GetSpriteTileOffsetForEngine(void *, s32);
void  DrawTileGraphicToLayers(void *, s32, s32, s32, u8, s32, s32);
void FillCanvas(void *, s32);
void DrawScaledTileMask(void *, s32, s32, s32, s32);
void FillTilemapRange(void *, u16);
void DrawTiledWindow(void *, u32, u32, s32, s32, void *);
void SetEntryAnimation(void *, s32, s32);
void InitPreviewDescriptor(void *, void *, s32, s16);

void DrawRecordSlotPreview(void *arg0) {
    struct ObjectFields {
        u8 reserved_0[12864];
        s32 field_3240;
        s32 field_3244;
    };

    s32 outgoing_8;
    s32 outgoing_4;
    s32 outgoing_0;
    s32 temp_r1;
    void *temp_r1_2;

    if ((s32) ((struct ObjectFields *)arg0)->field_3240 >= 1) {
        FillTilemapRange(&target_021a0b0c, 0U);
        FillTilemapRange(&gBgLayers, 0U);
        SetEntryAnimation(arg0 + 0x2BE8, 0, ((struct ObjectFields *)arg0)->field_3240 - 1);
        FillCanvas(arg0 + 0x24D8, 0);
        temp_r1 = GetRecordSlotData(((struct ObjectFields *)arg0)->field_3244, ((struct ObjectFields *)arg0)->field_3240 - 1);
        outgoing_0 = 1;
        DrawScaledTileMask(arg0 + 0x24D8, temp_r1, 0xE, 1, outgoing_0);
        InitPreviewDescriptor(arg0 + 0x3234, arg0 + 0x24D8, 0x17, 2);
        temp_r1_2 = arg0 + 0x24D8;
        M2C_FIELD(arg0, void **, 0x3234) = temp_r1_2;
        GetSpriteTileOffsetForEngine(arg0 + 0x3234, (s32) temp_r1_2);
        outgoing_0 = 1;
        outgoing_4 = 0;
        outgoing_8 = 0;
        DrawTileGraphicToLayers(arg0 + 0x3234, 4, 4, 0, (u8) outgoing_0, outgoing_4, outgoing_8);
        outgoing_0 = 0x12;
        outgoing_4 = arg0 + 0x2500;
        DrawTiledWindow(&gBgLayers, 3U, 3U, 0x1A, outgoing_0, (void *) outgoing_4);
    }
}

