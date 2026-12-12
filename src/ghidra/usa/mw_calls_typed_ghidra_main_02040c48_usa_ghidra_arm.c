/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadKeyboardTilemap main_02040c48_usa_ghidra
#define LoadTwoResources target_0200136c
#define ReleaseTileBuffer target_02008dec
#define LoadScreenTilemap target_02009380
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;
extern u8 target_020b80c4[];
extern u8 target_020c20f0[];
extern void LoadTwoResources();
extern void ReleaseTileBuffer();
extern void LoadScreenTilemap();

void LoadKeyboardTilemap(undefined *arg0)

{
  LoadTwoResources((undefined *)((u32)target_020c20f0));
  ReleaseTileBuffer(arg0 + 0x188);
  LoadScreenTilemap(arg0 + 0x188,*(int *)(&(*(u8 *)target_020b80c4) + *(int *)(arg0 + 0x1c8) * 4),0,0);
  return;
}

