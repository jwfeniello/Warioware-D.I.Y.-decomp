/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupMenuSpriteTilemap ov004_021e5fcc_usa_global_method
#define gSubBg1 target_021a0b34
#define LoadTwoResources target_0200136c_a1
#define SetupSpriteWithResource target_02007a40_a5
#define GetSpriteShapeSizeIndex target_02007eb0_a1
#define gPalettes target_021a0a6c
#define FillTileGrid target_020095d4_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef unsigned char uchar;
extern "C" s32 LoadTwoResources(s32);
extern "C" s32 SetupSpriteWithResource(s32, s32, s32, s32, s32);
extern "C" s32 GetSpriteShapeSizeIndex(s32);
extern "C" u8 gPalettes[];
extern "C" u8 target_021ee398[];
extern "C" u8 target_021f0db8[];
extern "C" void FillTileGrid(void *, s32);

struct Object_021a0b34 {
    void method_02009380(s32, s32, s32);
};
extern "C" Object_021a0b34 gSubBg1;
extern "C" void SetupMenuSpriteTilemap(void *arg0,short arg1,uchar arg2)

{
  int iVar1;
  
  LoadTwoResources(((u32)target_021f0db8));
  iVar1 = GetSpriteShapeSizeIndex(0x24);
  SetupSpriteWithResource(iVar1 * 0xc + ((u32)gPalettes),0x160,(int)((u8 *)arg0) + 0x3154,(uint)arg2 << 5,0x20);
  gSubBg1.method_02009380((s32)(*(int **)(arg1 * 0x14 + ((u32)target_021ee398) + (uint)arg2 * 4)), (s32)(0), (s32)(0));
  FillTileGrid((void *)((u32)(&gSubBg1)),0xb);
  return;
}

