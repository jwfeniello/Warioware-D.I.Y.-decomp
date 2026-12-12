/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadTilePanelSmallAlt ov000_021e1130_usa_linear_blocks
#define LoadTileResourceAt target_02008fac
#define gMainBg1 target_021a0ae4
#define QueueCanvasToVram target_01ff87cc
#define LoadScreenGraphicsByIndex target_021e1d7c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern s32 LoadTileResourceAt(s32, s32, s32);
extern u8 gMainBg1[];
extern u8 target_021e1ee8[];
extern u8 target_021e1f84[];
extern void QueueCanvasToVram(void *, s32, s32);
extern void LoadScreenGraphicsByIndex(void *, s32, s32);

void LoadTilePanelSmallAlt(void * arg0, s32 arg1) {
    u32 value0 = *(u32 *)((((u32)target_021e1f84) + (arg1 << 2)));
    LoadScreenGraphicsByIndex((void *)(((u32)arg0)), 0x14u, value0);
    u32 value1 = *(u32 *)((((u32)target_021e1ee8) + (arg1 << 2)));
    QueueCanvasToVram((void *)(((value1 * 0x28u) + (((u32)arg0) + 0x24e8))), 0x15u, 0);
    LoadTileResourceAt(((u32)gMainBg1), 0, ((arg1 * 0x14u) + (((u32)arg0) + 0x28d0)));
}

