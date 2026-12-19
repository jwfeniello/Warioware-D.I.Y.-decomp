/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_UpdateResult ov025_021eb1bc_usa_ast
#define LoadTileResourceAt target_02008fac
#define LoadSceneBackgroundCharData target_02008a28
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern u32 LoadSceneBackgroundCharData(u32, u32, u32, u32);
extern u32 LoadTileResourceAt(u32, u32, u32);
extern u8 target_021a0af8[];
extern u8 target_021a0b48[];
extern u8 target_021efe28[];
extern u8 target_021efe78[];

void NineVoltStage_UpdateResult(void *arg0, s32 arg1)
{
  u32 value0;
  u8 value2;
  u32 value5;
  u8 value7;
  value0 = *((u32 *) (((u32) target_021efe28) + ((0xau - (((s32) arg1) >> 0xcu)) << 2)));
  LoadSceneBackgroundCharData(0x16u, value0, 0, 1);
  value2 = *((u8 *) (((u32) arg0) + 0x44fe0));
  if (value2 != 0)
  {
    LoadTileResourceAt((u32) target_021a0af8, 0, (((u32) arg0) + 0x4259c) + ((0xau - (((s32) arg1) >> 0xcu)) * 0x14u));
  }
  else
  {
    LoadTileResourceAt((u32) target_021a0af8, 0, (((u32) arg0) + 0x4240c) + ((0xau - (((s32) arg1) >> 0xcu)) * 0x14u));
  }
  value5 = *((u32 *) (((u32) target_021efe78) + ((0xau - (((s32) arg1) >> 0xcu)) << 2)));
  LoadSceneBackgroundCharData(0x26u, value5, 0, 1);
  value0 = (u32) arg0;
  value7 = *((u8 *) (value0 + 0x44fe0));
  if (value7 != 0)
  {
    LoadTileResourceAt((u32) target_021a0b48, 0, (value0 + 0x42664) + ((0xau - (((s32) arg1) >> 0xcu)) * 0x14u));
    return;
  }
  LoadTileResourceAt((u32) target_021a0b48, 0, (((u32) arg0) + 0x424d4) + ((0xau - (((s32) arg1) >> 0xcu)) * 0x14u));
  return;
}

