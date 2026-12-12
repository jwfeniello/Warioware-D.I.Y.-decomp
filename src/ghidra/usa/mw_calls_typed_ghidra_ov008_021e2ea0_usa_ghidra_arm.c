/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadTextEditorTilemaps ov008_021e2ea0_usa_ghidra
#define LoadScreenTilemap target_02009380
#define gBgLayers target_021a0ad0
#define LoadTwoResources target_0200136c
#define FillTilemapRange target_02008e20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;
extern u8 gBgLayers[];
extern u8 target_021a0b20[];
extern u8 target_021a0b48[];
extern u8 target_021a2c34[];
extern u8 target_021e56e8[];
extern u8 target_021e56f4[];
extern u8 target_021e63a4[];
extern void LoadTwoResources();
extern void FillTilemapRange();
extern void LoadScreenTilemap();

void LoadTextEditorTilemaps(void)

{
  LoadTwoResources((undefined *)((u32)target_021e63a4));
  LoadScreenTilemap((undefined *)((u32)gBgLayers),*(int *)((*(s32 *)target_021a2c34) * 4 + ((u32)target_021e56e8)),0,0);
  FillTilemapRange((undefined *)((u32)target_021a0b20),0);
  LoadScreenTilemap((undefined *)((u32)target_021a0b48),*(int *)((*(s32 *)target_021a2c34) * 4 + ((u32)target_021e56f4)),0,0);
  return;
}

