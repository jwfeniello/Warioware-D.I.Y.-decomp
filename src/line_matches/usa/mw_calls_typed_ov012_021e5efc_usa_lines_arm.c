/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawObjectTileUsageCounters ov012_021e5efc_usa_lines
#define gMainBg1 target_021a0ae4
#define DrawNumber target_02037970
#define CountArtBlocks target_02031200
#define GetFreeObjectTileCount target_0203135c
#define gSaveManagerHigh target_021cad24
#define CopyTilemap target_02008fe0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef unsigned int uint;
typedef unsigned short ushort;
typedef int bool;
typedef unsigned char undefined;
extern u16 CountArtBlocks();
extern u16 GetFreeObjectTileCount();
extern u8 gMainBg1[];
extern u8 target_021a2c98[];
extern u8 target_021b5d24[];
extern u8 gSaveManagerHigh[];
extern void CopyTilemap();
extern void DrawNumber();

void DrawObjectTileUsageCounters(int arg0)

{
  ushort uVar1;
  ushort uVar2;
  int arg3;
  int arg2;
  
  uVar1 = GetFreeObjectTileCount(((u32)target_021b5d24));
  arg3 = 0;
  arg2 = 0;
  do {
    if (*(u8 *)(arg0 + arg2 + 0x1e828) != '\0') {
      uVar2 = CountArtBlocks((*(s32 *)(gSaveManagerHigh+0xb2c)),(*(s32 *)target_021a2c98),arg2);
      arg3 = arg3 + (uint)uVar2;
    }
    arg2 = arg2 + 1;
  } while (arg2 < 4);
  CopyTilemap((undefined *)((u32)gMainBg1),3,5,(undefined *)(arg0 + 0x280c));
  DrawNumber(((u32)gMainBg1),9,7,(uint)uVar1,3,0xf);
  DrawNumber(((u32)gMainBg1),0x11,7,arg3,3,0xf);
  DrawNumber(((u32)gMainBg1),0x19,7,(uint)uVar1 - arg3,4,0xf);
  return;
}

