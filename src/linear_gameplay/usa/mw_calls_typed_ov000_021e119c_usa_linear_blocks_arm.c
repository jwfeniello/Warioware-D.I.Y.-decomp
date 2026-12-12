/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadTilePanelLargeAlt ov000_021e119c_usa_linear_blocks
#define LoadTileResourceAt target_02008fac
#define gSubBg1 target_021a0b34
#define QueueCanvasToVram target_01ff87cc
#define LoadScreenGraphicsByIndex target_021e1d7c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern s32 LoadTileResourceAt(s32, s32, s32);
extern u8 gSubBg1[];
extern u8 target_021e1ee8[];
extern u8 target_021e1f84[];
extern void QueueCanvasToVram(void *, s32, s32);
extern void LoadScreenGraphicsByIndex(void *, s32, s32);

void LoadTilePanelLargeAlt(void * arg0, s32 arg1) {
    u32 value0 = *(u32 *)((((u32)target_021e1f84) + (arg1 << 2)));
    LoadScreenGraphicsByIndex((void *)(((u32)arg0)), 0x24u, value0);
    u32 value1 = *(u32 *)((((u32)target_021e1ee8) + (arg1 << 2)));
    QueueCanvasToVram((void *)(((value1 * 0x28u) + (((u32)arg0) + 0x24e8))), 0x25u, 0);
    LoadTileResourceAt(((u32)gSubBg1), 0, ((arg1 * 0x14u) + (((u32)arg0) + 0x28d0)));
}

