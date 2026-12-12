/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadTilePanelSmall ov000_021e1058_usa_m2c_tables_sweep_sp2p4_array5
#define LoadTilePanelLarge ov000_021e10c4_usa_m2c_tables_sweep_sp2p4_array5
#define LoadTilePanelSmallAlt ov000_021e1130_usa_m2c_tables_sweep_sp2p4_array5
#define LoadTilePanelLargeAlt ov000_021e119c_usa_m2c_tables_sweep_sp2p4_array5
#define QueueCanvasToVram target_01ff87cc
#define LoadTileResourceAt target_02008fac
#define LoadScreenGraphicsByIndex target_021e1d7c
#define gBgLayers target_021a0ad0
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

M2C_UNK QueueCanvasToVram();
M2C_UNK LoadTileResourceAt();
extern M2C_UNK gBgLayers;
extern M2C_UNK gMainBg1;
extern M2C_UNK target_021a0b20;
extern M2C_UNK gSubBg1;
extern M2C_UNK target_021e1ee8;
extern M2C_UNK target_021e1f84;
void LoadScreenGraphicsByIndex();

void LoadTilePanelSmall(void *arg0, s32 arg1) {
    LoadScreenGraphicsByIndex(arg0, 0x14, *(u32 *)((u8 *)&target_021e1f84 + ((arg1 * 4))));
    QueueCanvasToVram((void *) ((*(u32 *)((u8 *)&target_021e1ee8 + ((arg1 * 4))) * 0x28) + (s32) (arg0 + 0x24E8)), 0x14, 0);
    LoadTileResourceAt(&gBgLayers, 0, (void *) ((arg1 * 0x14) + (s32) (arg0 + 0x28D0)));
}

void LoadTilePanelLarge(void *arg0, s32 arg1) {
    LoadScreenGraphicsByIndex(arg0, 0x24, *(u32 *)((u8 *)&target_021e1f84 + ((arg1 * 4))));
    QueueCanvasToVram((void *) ((*(u32 *)((u8 *)&target_021e1ee8 + ((arg1 * 4))) * 0x28) + (s32) (arg0 + 0x24E8)), 0x24, 0);
    LoadTileResourceAt(&target_021a0b20, 0, (void *) ((arg1 * 0x14) + (s32) (arg0 + 0x28D0)));
}

void LoadTilePanelSmallAlt(void *arg0, s32 arg1) {
    LoadScreenGraphicsByIndex(arg0, 0x14, *(u32 *)((u8 *)&target_021e1f84 + ((arg1 * 4))));
    QueueCanvasToVram((void *) ((*(u32 *)((u8 *)&target_021e1ee8 + ((arg1 * 4))) * 0x28) + (s32) (arg0 + 0x24E8)), 0x15, 0);
    LoadTileResourceAt(&gMainBg1, 0, (void *) ((arg1 * 0x14) + (s32) (arg0 + 0x28D0)));
}

void LoadTilePanelLargeAlt(void *arg0, s32 arg1) {
    LoadScreenGraphicsByIndex(arg0, 0x24, *(u32 *)((u8 *)&target_021e1f84 + ((arg1 * 4))));
    QueueCanvasToVram((void *) ((*(u32 *)((u8 *)&target_021e1ee8 + ((arg1 * 4))) * 0x28) + (s32) (arg0 + 0x24E8)), 0x25, 0);
    LoadTileResourceAt(&gSubBg1, 0, (void *) ((arg1 * 0x14) + (s32) (arg0 + 0x28D0)));
}

